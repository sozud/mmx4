#include "common.h"
#include "main/165A0.h"
#include "main/195B4.h"
#include "main/55C4.h"
#include "main/main_palette_data.h"
#include "main/objects.h"
#include "main/stage_layouts.h"
#include "main/stage_object_record_tables.h"
#include "editor_data.h"
#include "editor_controller.h"
#include "editor_iso.h"
#include "editor_pick.h"

#include <limits.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define EDITOR_QUEUE_CAP 64
#define EDITOR_PICK_MAX 8192

#define EXE_NAME "SLUS_005.61"
#define EXE_PALETTE_OFFSET (0x800 + (0x800F1660 - 0x80010000))

extern union MainPaletteData D_800F1660;

static struct EditorPaletteSet palettes;
static struct EditorIsoIndex iso;
static int iso_state;
static char disc_path[1024] = "disks/mmx4.us.cue";
static int exe_registered;
static struct {
    int active;
    uint32_t lba, count, next, offset;
    uint32_t entries[2 * 254];
} arc;
static struct EditorPalettePick pick;
static int pick_requested, pick_x, pick_y;
static struct EditorPickPacket frame_packets[EDITOR_PICK_MAX];
static int frame_packet_count;
static int tile_users[128];
static struct {
    int source, palette, requested;
    int working_copies, tile_users, draw_users;
} selection = { -1, -1, 0, 0, 0, 0 };

_Static_assert(sizeof(struct EditorObject) == sizeof(struct StageObjectRecord),
    "editor and game object records must match");

struct Request {
    enum EditorActionKind kind;
    int args[6];
    char directory[512];
};

struct PreviewSlot {
    int index, type, id, subtype, pending, available;
    unsigned revision;
    struct EditorSpriteBounds bounds;
    uint8_t rgba[EDITOR_SPRITE_SIZE * EDITOR_SPRITE_SIZE * 4];
};

struct ScreenPreviewSlot {
    int screen, pending, available;
    unsigned revision;
    uint8_t rgba[EDITOR_SCREEN_SIZE * EDITOR_SCREEN_SIZE * 4];
};

static struct {
    struct EditorDocument model;
    struct StageObjectRecord* source_normal;
    struct StageObjectRecord* source_start;
    u8* source_layout;
    size_t tile_attr_bytes;
    struct Request queue[EDITOR_QUEUE_CAP];
    int ready, queue_count, wants_play;
    char error[160];
    struct PreviewSlot preview[EDITOR_PREVIEW_SLOTS];
    struct ScreenPreviewSlot screen_preview[EDITOR_PREVIEW_SLOTS];
} editor;

static uint16_t preview_vram[EDITOR_VRAM_WIDTH * EDITOR_VRAM_HEIGHT];
static struct EditorSpriteSource preview_source;
static int preview_found;
static struct PreviewSlot* preview_current;

static void find_preview_object(struct ObjectHeader* object)
{
    if (!object->active || !object->backref || preview_found)
        return;
    uintptr_t address = (uintptr_t)object->backref;
    uintptr_t start = (uintptr_t)editor.model.normal;
    uintptr_t end = (uintptr_t)(editor.model.normal + editor.model.normal_count);
    if (address < start || address >= end || (address - start) % sizeof(editor.model.normal[0]) != 0)
        return;
    int index = (int)((address - start) / sizeof(editor.model.normal[0]));
    const struct EditorObject* record = &editor.model.normal[index];
    if (preview_current->index >= 0 ? index != preview_current->index : record->type != preview_current->type || record->id != preview_current->id || record->subtype != preview_current->subtype)
        return;
    preview_found = mmx4_pc_editor_sprite_source(object, &preview_source);
}

extern void func_800264D0(s32 layer, s32 x, s32 y);

static void set_error(const char* message)
{
    snprintf(editor.error, sizeof(editor.error), "%s", message);
}

static u64 hash_bytes(u64 hash, const void* source, size_t count)
{
    const u8* bytes = source;
    for (size_t i = 0; i < count; i++) {
        hash ^= bytes[i];
        hash *= UINT64_C(1099511628211);
    }
    return hash;
}

static void refresh_cell(int index)
{
    const struct EditorDocument* doc = &editor.model;
    int size = doc->width * doc->height;
    int layer = index / size;
    int cell = index % size;
    int x = cell % doc->width, y = cell / doc->width;
    int min_x = background_objects[layer].x_pos.i.hi / 16 - 1;
    int min_y = background_objects[layer].y_pos.i.hi / 16 - 1;
    for (int ty = y * 16; ty < y * 16 + 16; ty++) {
        if (ty < min_y || ty >= min_y + 32)
            continue;
        for (int tx = x * 16; tx < x * 16 + 16; tx++) {
            if (tx >= min_x && tx < min_x + 32)
                func_800264D0(layer, tx, ty);
        }
    }
}

#define EACH_POOL(fn)                                      \
    do {                                                   \
        for (size_t i = 0; i < COUNT(main_objects); i++)   \
            fn((struct ObjectHeader*)&main_objects[i]);    \
        for (size_t i = 0; i < COUNT(weapon_objects); i++) \
            fn((struct ObjectHeader*)&weapon_objects[i]);  \
        for (size_t i = 0; i < COUNT(visual_objects); i++) \
            fn((struct ObjectHeader*)&visual_objects[i]);  \
        for (size_t i = 0; i < COUNT(effect_objects); i++) \
            fn((struct ObjectHeader*)&effect_objects[i]);  \
        for (size_t i = 0; i < COUNT(item_objects); i++)   \
            fn((struct ObjectHeader*)&item_objects[i]);    \
        for (size_t i = 0; i < COUNT(misc_objects); i++)   \
            fn((struct ObjectHeader*)&misc_objects[i]);    \
        for (size_t i = 0; i < COUNT(g_QuadObjects); i++)  \
            fn((struct ObjectHeader*)&g_QuadObjects[i]);   \
        for (size_t i = 0; i < COUNT(layer_objects); i++)  \
            fn((struct ObjectHeader*)&layer_objects[i]);   \
    } while (0)

static void rewire_object(struct ObjectHeader* object)
{
    uintptr_t address, start, end;
    if (!object->active || !object->backref)
        return;
    address = (uintptr_t)object->backref;
    start = (uintptr_t)editor.source_normal;
    end = (uintptr_t)(editor.source_normal + editor.model.normal_count);
    if (address >= start && address < end && (address - start) % sizeof(editor.model.normal[0]) == 0) {
        size_t index = (address - start) / sizeof(editor.model.normal[0]);
        object->backref = &editor.model.normal[index];
    }
}

static struct EditorObject* changed_object;
static void despawn_changed_object(struct ObjectHeader* object)
{
    if (object->active && object->backref == changed_object) {
        ZeroObjectState(object);
        object->backref = NULL;
    }
}

static void spawn_near_camera(void)
{
    int x = background_objects[0].x_pos.i.hi;
    int y = background_objects[0].y_pos.i.hi;
    func_80028FEC(x - 0x30, x + 0x170, y - 0x30, y + 0x120, 0);
}

static void screen_changed(void* context, int index, uint8_t screen)
{
    (void)context;
    D_80141BE8[index] = screen;
    refresh_cell(index);
}

static void object_changed(void* context, int index, const struct EditorObject* object)
{
    (void)context;
    changed_object = &editor.model.normal[index];
    EACH_POOL(despawn_changed_object);
    changed_object->flags &= (u8)~1;
    if (!(object->flags & 0x80))
        spawn_near_camera();
}

static void host_spawn_now(void* context)
{
    (void)context;
    spawn_near_camera();
}

static void host_restart(void* context)
{
    (void)context;
    engine_obj.state = 5;
    editor.wants_play = 1;
}

static void document_loaded(void* context, const struct EditorDocument* document)
{
    (void)context;
    memcpy(D_80141BE8, document->layout,
        (size_t)document->width * document->height * 3);
    func_800261B4(-1);
}

static void host_palettes_changed(void* context)
{
    (void)context;
    if (SP_PALETTE)
        LoadImage(&D_800F1658, (u_long*)SP_PALETTE);
    need_palette_load |= 1;
}

static const struct EditorHost game_host = {
    NULL, screen_changed, object_changed, host_spawn_now, document_loaded,
    host_restart, host_palettes_changed
};

static int fallback_preview_source(int type, int id, int subtype,
    struct EditorSpriteSource* source)
{
    if (!SP_MENU_FRAMES || !D_801406A8)
        return 0;
    int resource;
    if (type == 0) {
        resource = (u8)func_8002938C(id);
        editor_sprite_stage_source(source,
            (const uint8_t*)SP_MENU_FRAMES + SP_MENU_FRAMES[resource],
            D_801406A8[resource] >> 7,
            SOME_COORDINATE_CONVERSION(resource));
        return 1;
    }
    if (type == 4 && id == 4) {
        editor_sprite_stage_source(source,
            (const uint8_t*)SP_MENU_FRAMES + SP_MENU_FRAMES[6],
            D_801406A8[6] >> 7, 0x78C0);
        source->active = 1;
        return 1;
    }
    if (type == 4 && id == 8) {
        resource = (u8)func_8002938C(0x80);
        editor_sprite_stage_source(source,
            (const uint8_t*)SP_MENU_FRAMES + SP_MENU_FRAMES[resource],
            D_801406A8[resource] >> 7,
            SOME_COORDINATE_CONVERSION(resource));
        source->active = 0x49;
        return 1;
    }
    if (type == 5 && id == 0) {
        editor_sprite_stage_source(source,
            (const uint8_t*)SP_MENU_FRAMES + SP_MENU_FRAMES[9],
            0x1511, 0x7904);
        source->active = 1;
        source->frame_index = (uint8_t)subtype;
        return 1;
    }
    if (type == 5 && id == 43) {
        resource = (u8)func_8002938C(0x45);
        editor_sprite_stage_source(source,
            (const uint8_t*)SP_MENU_FRAMES + SP_MENU_FRAMES[resource],
            D_801406A8[resource] >> 7,
            SOME_COORDINATE_CONVERSION(resource));
        return 1;
    }
    return 0;
}

static void update_preview(struct PreviewSlot* slot)
{
    int type = slot->type;
    int id = slot->id;
    int supported = slot->index >= 0 && slot->index < editor.model.normal_count;
    slot->pending = 0;
    slot->available = 0;
    if (!supported) {
        for (int i = 0; i < editor.model.base_normal_count; i++) {
            const struct EditorObject* template = &editor.model.templates[i];
            if (template->type == type && template->id == id && template->subtype == slot->subtype) {
                supported = 1;
                break;
            }
        }
    }
    if (!supported) {
        slot->revision++;
        return;
    }
    preview_found = 0;
    preview_current = slot;
    memset(&preview_source, 0, sizeof(preview_source));
    EACH_POOL(find_preview_object);
    if (slot->index >= 0 && slot->index < editor.model.normal_count) {
        const struct EditorObject* record = &editor.model.normal[slot->index];
        type = record->type;
        id = record->id;
    }
    if (!preview_found)
        preview_found = fallback_preview_source(type, id, slot->subtype,
            &preview_source);
    if (preview_found) {
        slot->available = editor_sprite_render(&preview_source,
            preview_vram, slot->rgba, sizeof(slot->rgba));
        if (slot->available)
            slot->available = editor_sprite_bounds(slot->rgba,
                sizeof(slot->rgba), &slot->bounds);
    }
    fprintf(stderr, "MMX4 editor: preview %s (type %d id %d subtype %d tex %04x clut %04x frame %u)\n",
        slot->available ? "ready" : "unavailable", type, id,
        slot->subtype, preview_source.texture, preview_source.clut,
        preview_source.frame_index);
    slot->revision++;
}

static void update_screen_preview(struct ScreenPreviewSlot* slot)
{
    slot->pending = 0;
    slot->available = 0;
    if (slot->screen >= 0 && slot->screen < editor.model.placeable_screen_count) {
        const uint16_t* screens = (const uint16_t*)pc_archive_slots[0];
        const uint32_t* attributes = (const uint32_t*)pc_archive_slots[1];
        slot->available = editor_screen_render(
            screens + (size_t)slot->screen * 256, attributes,
            editor.tile_attr_bytes / sizeof(*attributes), preview_vram,
            slot->rgba, sizeof(slot->rgba));
    }
    slot->revision++;
}

static void detach_stage(void)
{
    int stage = editor.model.stage;
    int substage = editor.model.substage;
    D_800F43C8[stage][substage] = editor.source_normal;
    D_800F4430[stage][substage] = editor.source_start;
    D_8010FFDC[stage][substage] = editor.source_layout;
    editor.ready = 0;
    editor.queue_count = 0;
    for (int i = 0; i < EDITOR_PREVIEW_SLOTS; i++) {
        editor.preview[i].available = editor.preview[i].pending = 0;
        editor.preview[i].revision++;
        editor.screen_preview[i].available = editor.screen_preview[i].pending = 0;
        editor.screen_preview[i].revision++;
    }
}

static int import_stage(void)
{
    struct StageObjectRecord* normal;
    struct StageObjectRecord* first_start;
    u8* layout;
    int stage = engine_obj.stage, substage = engine_obj.substage;
    int normal_count, start_count, screen_count, archive_screen_count;
    int max_tile = 0;
    u64 asset_hash = UINT64_C(14695981039346656037);
    if (editor.ready || engine_obj.state != 6 || stage < 0 || stage >= (int)COUNT(D_800F43C8) || substage < 0 || substage >= (int)COUNT(D_800F43C8[0]) || layout_width == 0 || layout_height == 0 || layout_size != layout_width * layout_height || layout_size > EDITOR_MAX_CELLS || !pc_archive_slots[0] || !pc_archive_slots[1])
        return 0;
    normal = D_800F43C8[stage][substage];
    first_start = D_800F4430[stage][substage];
    layout = D_8010FFDC[stage][substage];
    if (!normal || !first_start || first_start <= normal || first_start - normal > EDITOR_MAX_NORMAL + 1 || !layout)
        return 0;
    normal_count = (int)(first_start - normal - 1);
    if (normal[normal_count].object_type != 0xff)
        return 0;
    for (start_count = 0; start_count < EDITOR_MAX_START && first_start[start_count].object_type != 0xff; start_count++) { }
    if (start_count == EDITOR_MAX_START)
        return 0;
    archive_screen_count = (int)((pc_archive_slots[1] - pc_archive_slots[0]) / 512);
    if (archive_screen_count <= 0 || archive_screen_count > 256)
        return 0;
    screen_count = archive_screen_count;
    for (int i = 0; i < layout_size * 3; i++) {
        if ((int)layout[i] >= screen_count)
            screen_count = (int)layout[i] + 1;
    }
    for (int i = 0; i < archive_screen_count * 256; i++) {
        int tile = ((u16*)pc_archive_slots[0])[i] & 0x3fff;
        if (tile > max_tile)
            max_tile = tile;
    }
    editor.tile_attr_bytes = ((size_t)max_tile + 1) * 4;
    editor_palette_tile_users((const uint16_t*)pc_archive_slots[0],
        (size_t)archive_screen_count * 256, (const uint32_t*)pc_archive_slots[1],
        editor.tile_attr_bytes / 4, tile_users, (int)COUNT(tile_users));
    asset_hash = hash_bytes(asset_hash, pc_archive_slots[0],
        (size_t)(pc_archive_slots[1] - pc_archive_slots[0]));
    editor.model.palettes = &palettes;
    if (!editor_doc_init(&editor.model, stage, substage, layout_width, layout_height,
            screen_count, archive_screen_count,
            layout, (const struct EditorObject*)normal,
            normal_count, (const struct EditorObject*)first_start, start_count, asset_hash)) {
        set_error("Unable to import stage data");
        return 0;
    }
    editor.source_normal = normal;
    editor.source_start = first_start;
    editor.source_layout = layout;
    EACH_POOL(rewire_object);
    D_800F43C8[stage][substage] = (struct StageObjectRecord*)editor.model.normal;
    D_800F4430[stage][substage] = (struct StageObjectRecord*)editor.model.start;
    D_8010FFDC[stage][substage] = editor.model.layout;
    editor.ready = 1;
    set_error("");
    fprintf(stderr, "MMX4 editor: attached stage %d-%d (%dx%d, %d placeable screens, %d layout IDs, %d objects)\n",
        stage, substage, editor.model.width, editor.model.height,
        editor.model.placeable_screen_count, editor.model.screen_count,
        editor.model.normal_count);
    return 1;
}

static struct Request* enqueue(enum EditorActionKind kind)
{
    struct Request* request;
    if (!editor.ready || editor.queue_count == EDITOR_QUEUE_CAP)
        return NULL;
    request = &editor.queue[editor.queue_count++];
    memset(request, 0, sizeof(*request));
    request->kind = kind;
    return request;
}

static void register_exe(void);
static void process_palette_requests(void);

void mmx4_editor_present_paused(void)
{
    RECT draw = cur_draw_info->drawenv.clip;
    int x = cur_draw_info->dispenv.disp.x, y = cur_draw_info->dispenv.disp.y;
    if (draw.x == x && draw.y == y)
        return;
    MoveImage(&draw, x, y);
}

void mmx4_editor_tick(void)
{
    editor.wants_play = 0;
    register_exe();
    if (editor.ready && engine_obj.state == 6 && (engine_obj.stage != editor.model.stage || engine_obj.substage != editor.model.substage))
        detach_stage();
    import_stage();
    if (!editor.ready)
        return;
    for (int i = 0; i < editor.queue_count; i++) {
        struct Request* request = &editor.queue[i];
        struct EditorAction action = { .kind = request->kind,
            .directory = request->directory };
        memcpy(action.args, request->args, sizeof(action.args));
        editor_action_apply(&editor.model, &game_host, &action,
            editor.error, sizeof(editor.error));
    }
    editor.queue_count = 0;
    process_palette_requests();
    int preview_pending = 0;
    for (int i = 0; i < EDITOR_PREVIEW_SLOTS; i++)
        preview_pending |= editor.preview[i].pending | editor.screen_preview[i].pending;
    if (preview_pending) {
        RECT rect = { 0, 0, EDITOR_VRAM_WIDTH, EDITOR_VRAM_HEIGHT };
        StoreImage(&rect, (u_long*)preview_vram);
        for (int i = 0; i < EDITOR_PREVIEW_SLOTS; i++)
            if (editor.preview[i].pending)
                update_preview(&editor.preview[i]);
        for (int i = 0; i < EDITOR_PREVIEW_SLOTS; i++)
            if (editor.screen_preview[i].pending)
                update_screen_preview(&editor.screen_preview[i]);
    }
}

struct EditorState mmx4_editor_state(void)
{
    const struct EditorDocument* doc = &editor.model;
    struct EditorState state = { 0 };
    state.stage = engine_obj.stage;
    state.substage = engine_obj.substage;
    state.ready = editor.ready && engine_obj.state == 6 && engine_obj.stage == doc->stage && engine_obj.substage == doc->substage;
    if (!state.ready)
        return state;
    state.width = doc->width;
    state.height = doc->height;
    state.screen_count = doc->placeable_screen_count;
    state.camera_x = background_objects[0].x_pos.i.hi;
    state.camera_y = background_objects[0].y_pos.i.hi;
    state.player_x = g_Player.x_pos.i.hi;
    state.player_y = g_Player.y_pos.i.hi;
    state.checkpoint = engine_obj.checkpoint;
    state.normal_count = doc->normal_count;
    state.start_count = doc->start_count;
    state.revision = doc->revision;
    state.can_undo = doc->history_pos > 0;
    state.can_redo = doc->history_pos < doc->history_count;
    return state;
}

const u8* mmx4_editor_layout(void) { return editor.model.layout; }
const struct EditorObject* mmx4_editor_objects(void) { return editor.model.normal; }
const char* mmx4_editor_error(void) { return editor.error; }
int mmx4_editor_wants_play(void) { return editor.wants_play; }
int mmx4_editor_catalog_count(void)
{
    return editor.ready ? editor_doc_catalog_count(&editor.model) : 0;
}

int mmx4_editor_catalog_get(int catalog_index, struct EditorObject* object)
{
    return editor.ready && editor_doc_catalog_get(&editor.model, catalog_index, object);
}

int mmx4_editor_catalog_index(int type, int id, int subtype)
{
    return editor.ready ? editor_doc_catalog_index(&editor.model, type, id, subtype) : -1;
}

void mmx4_editor_preview_request(int slot_index, int index, int type, int id, int subtype)
{
    if (slot_index < 0 || slot_index >= EDITOR_PREVIEW_SLOTS)
        return;
    struct PreviewSlot* slot = &editor.preview[slot_index];
    if (slot->index == index && slot->type == type && slot->id == id && slot->subtype == subtype)
        return;
    slot->index = index;
    slot->type = type;
    slot->id = id;
    slot->subtype = subtype;
    slot->pending = 1;
    slot->available = 0;
}

const uint8_t* mmx4_editor_preview_pixels(int slot_index)
{
    if (slot_index < 0 || slot_index >= EDITOR_PREVIEW_SLOTS)
        return NULL;
    return editor.preview[slot_index].available ? editor.preview[slot_index].rgba : NULL;
}

unsigned mmx4_editor_preview_revision(int slot_index)
{
    return slot_index >= 0 && slot_index < EDITOR_PREVIEW_SLOTS ? editor.preview[slot_index].revision : 0;
}

int mmx4_editor_preview_bounds(int slot_index, struct EditorSpriteBounds* bounds)
{
    if (!bounds || slot_index < 0 || slot_index >= EDITOR_PREVIEW_SLOTS || !editor.preview[slot_index].available)
        return 0;
    *bounds = editor.preview[slot_index].bounds;
    return 1;
}

void mmx4_editor_screen_preview_request(int slot_index, int screen)
{
    if (slot_index < 0 || slot_index >= EDITOR_PREVIEW_SLOTS || !editor.ready)
        return;
    struct ScreenPreviewSlot* slot = &editor.screen_preview[slot_index];
    if (slot->revision && slot->screen == screen)
        return;
    slot->screen = screen;
    slot->pending = 1;
    slot->available = 0;
}

const uint8_t* mmx4_editor_screen_preview_pixels(int slot_index)
{
    if (slot_index < 0 || slot_index >= EDITOR_PREVIEW_SLOTS)
        return NULL;
    return editor.screen_preview[slot_index].available ? editor.screen_preview[slot_index].rgba : NULL;
}

unsigned mmx4_editor_screen_preview_revision(int slot_index)
{
    return slot_index >= 0 && slot_index < EDITOR_PREVIEW_SLOTS ? editor.screen_preview[slot_index].revision : 0;
}
int mmx4_editor_manages_objects(const void* records)
{
    return editor.ready && records == editor.model.normal;
}

int mmx4_editor_collision_at(int world_x, int world_y)
{
    const struct EditorDocument* doc = &editor.model;
    int cell_x, cell_y, tile_x, tile_y, screen, tile;
    if (!editor.ready || world_x < 0 || world_y < 0 || world_x >= doc->width * 256 || world_y >= doc->height * 256)
        return 0;
    cell_x = world_x / 256;
    cell_y = world_y / 256;
    screen = doc->layout[cell_y * doc->width + cell_x];
    if (screen == 0 || screen >= doc->placeable_screen_count)
        return 0;
    tile_x = (world_x / 16) & 15;
    tile_y = (world_y / 16) & 15;
    tile = ((u16*)pc_archive_slots[0])[screen * 256 + tile_y * 16 + tile_x] & 0x3fff;
    if ((size_t)(tile + 1) * 4 > editor.tile_attr_bytes)
        return 0;
    return pc_archive_slots[1][tile * 4];
}

int mmx4_editor_paint(int x, int y, int screen)
{
    struct Request* request;
    if (!editor.ready || x < 0 || x >= editor.model.width || y < 0 || y >= editor.model.height || screen < 0 || screen >= editor.model.placeable_screen_count)
        return 0;
    request = enqueue(EDITOR_ACTION_PAINT);
    if (!request)
        return 0;
    request->args[0] = 0;
    request->args[1] = x;
    request->args[2] = y;
    request->args[3] = screen;
    return 1;
}

int mmx4_editor_place(int x, int y, int type, int id, int subtype)
{
    struct Request* request = enqueue(EDITOR_ACTION_PLACE);
    if (!request)
        return 0;
    request->args[0] = x;
    request->args[1] = y;
    request->args[2] = type;
    request->args[3] = id;
    request->args[4] = subtype;
    return 1;
}

int mmx4_editor_move(int index, int x, int y)
{
    struct Request* request = enqueue(EDITOR_ACTION_MOVE);
    if (!request)
        return 0;
    request->args[0] = index;
    request->args[1] = x;
    request->args[2] = y;
    return 1;
}

int mmx4_editor_set_object(int index, int x, int y, int type, int id, int subtype)
{
    struct Request* request = enqueue(EDITOR_ACTION_SET_OBJECT);
    if (!request)
        return 0;
    request->args[0] = index;
    request->args[1] = x;
    request->args[2] = y;
    request->args[3] = type;
    request->args[4] = id;
    request->args[5] = subtype;
    return 1;
}

int mmx4_editor_delete(int index)
{
    struct Request* request = enqueue(EDITOR_ACTION_DELETE);
    if (!request)
        return 0;
    request->args[0] = index;
    return 1;
}

void mmx4_editor_undo(void) { enqueue(EDITOR_ACTION_UNDO); }
void mmx4_editor_redo(void) { enqueue(EDITOR_ACTION_REDO); }
void mmx4_editor_spawn_now(void) { enqueue(EDITOR_ACTION_SPAWN_NOW); }
void mmx4_editor_restart(void) { enqueue(EDITOR_ACTION_RESTART); }

int mmx4_editor_save(const char* directory)
{
    struct EditorAction action = { .kind = EDITOR_ACTION_SAVE, .directory = directory };
    return editor.ready && editor_action_apply(&editor.model, &game_host, &action, editor.error, sizeof(editor.error));
}

int mmx4_editor_load(const char* directory)
{
    struct Request* request;
    if (!directory || !*directory || strlen(directory) >= sizeof(editor.queue[0].directory)) {
        set_error("Invalid project directory");
        return 0;
    }
    request = enqueue(EDITOR_ACTION_LOAD);
    if (!request)
        return 0;
    memcpy(request->directory, directory, strlen(directory) + 1);
    return 1;
}

void mmx4_editor_set_disc(const char* path)
{
    if (path && *path) {
        snprintf(disc_path, sizeof(disc_path), "%s", path);
        iso_state = 0;
    }
}

static const struct EditorIsoIndex* disc_index(void)
{
    if (iso_state == 0) {
        char error[160];
        iso_state = editor_iso_open(&iso, disc_path, error, sizeof(error)) ? 1 : -1;
        if (iso_state < 0)
            fprintf(stderr, "MMX4 editor: %s (%s)\n", error, disc_path);
    }
    return iso_state > 0 ? &iso : NULL;
}

static void report_palette_error(const char* message)
{
    if (message[0]) {
        set_error(message);
        fprintf(stderr, "MMX4 editor: %s\n", message);
    }
}

static void register_exe(void)
{
    const struct EditorIsoFile* file;
    char error[160];
    if (exe_registered)
        return;
    exe_registered = 1;
    file = editor_iso_by_path(disc_index(), EXE_NAME);
    editor_palette_register(&palettes, EDITOR_PALETTE_EXE, -1, -1, EXE_NAME,
        file ? file->lba : 0, EXE_PALETTE_OFFSET, (uint16_t*)&D_800F1660,
        sizeof(D_800F1660) / 2, error, sizeof(error));
    report_palette_error(error);
}

void mmx4_editor_arc_header(uint32_t lba, const uint32_t* header)
{
    uint32_t count = header[0];
    arc.active = count > 0 && count <= COUNT(arc.entries) / 2;
    if (!arc.active)
        return;
    arc.lba = lba;
    arc.count = count;
    arc.next = 0;
    arc.offset = 0x800;
    memcpy(arc.entries, header + 2, (size_t)count * 2 * sizeof(arc.entries[0]));
}

void mmx4_editor_arc_entry(uint32_t command, uint8_t* data, int32_t size)
{
    const struct EditorIsoFile* file;
    char name[EDITOR_PALETTE_NAME], error[160];
    uint32_t offset, slot;
    int source;
    if (!arc.active || arc.next >= arc.count)
        return;
    offset = arc.offset;
    if (arc.entries[arc.next * 2] != command) {
        arc.active = 0;
        return;
    }
    arc.offset += (arc.entries[arc.next * 2 + 1] + 0x7ff) & ~0x7ffu;
    arc.next++;
    slot = command & 0xff;
    if ((command >> 16) != 0 || (slot != 5 && slot != 9 && slot != 13) || size <= 0 || size % 32 != 0)
        return;
    file = editor_iso_by_lba(disc_index(), arc.lba);
    if (file)
        snprintf(name, sizeof(name), "%s", file->path);
    else
        snprintf(name, sizeof(name), "LBA%u", (unsigned)arc.lba);
    source = editor_palette_register(&palettes, EDITOR_PALETTE_ARC, (int)slot,
        mmx4_pc_file_index_for_lba(arc.lba), name, arc.lba, offset,
        (uint16_t*)data, (size_t)size / 2, error, sizeof(error));
    report_palette_error(error);
    if (source >= 0) {
        fprintf(stderr, "MMX4 editor: palette source %s slot %u at 0x%x (%d colours, %d edited)\n",
            name, (unsigned)slot, (unsigned)offset, (int)size / 2,
            editor_palette_edit_count(&palettes));
        need_palette_load |= 1;
    }
}

static void flatten_frame(void)
{
    const u8* table_start = (const u8*)&cur_draw_info->ordering_table.start;
    const u8* table_end = (const u8*)(&cur_draw_info->ordering_table.end + 1);
    P_TAG* primitive = (P_TAG*)&cur_draw_info->ordering_table.end;
    frame_packet_count = 0;
    for (int guard = 0; guard < EDITOR_PICK_MAX * 2 && primitive && (uintptr_t)primitive != 0xffffff && frame_packet_count < EDITOR_PICK_MAX; guard++) {
        int is_table = (const u8*)primitive >= table_start && (const u8*)primitive < table_end;
        unsigned len = is_table ? 0 : getlen(primitive);
        if (len > 0) {
            struct EditorPickPacket* packet = &frame_packets[frame_packet_count++];
            const u8* payload = (const u8*)primitive + offsetof(P_TAG, r0);
            u8 code = getcode(primitive);
            packet->code = code;
            packet->count = (uint8_t)(len < EDITOR_PICK_WORDS ? len : EDITOR_PICK_WORDS);
            for (unsigned i = 0; i < packet->count; i++) {
                if (code >= 0x20 && code < 0x80) {
                    memcpy(&packet->words[i], payload + i * 4, 4);
                } else {
                    u_long wide;
                    memcpy(&wide, payload + i * sizeof(wide), sizeof(wide));
                    packet->words[i] = (uint32_t)wide;
                }
            }
        }
        primitive = (P_TAG*)getaddr(primitive);
    }
}

static unsigned working_clut(int working)
{
    return (unsigned)(((480 + working / 16) << 6) | (working % 16));
}

static void palette_usage(int source, int palette, int* copies, int* tiles, int* draws)
{
    const uint16_t* colors = palettes.sources[source].edited + palette * EDITOR_PALETTE_COLORS;
    *copies = *tiles = *draws = 0;
    for (int w = 0; palettes.working && w < palettes.working_palettes; w++) {
        if (memcmp(palettes.working + w * EDITOR_PALETTE_COLORS, colors,
                EDITOR_PALETTE_COLORS * 2)
            != 0)
            continue;
        (*copies)++;
        if (w < (int)COUNT(tile_users))
            *tiles += tile_users[w];
        *draws += editor_pick_clut_users(frame_packets, frame_packet_count, working_clut(w));
    }
}

int mmx4_editor_find_working_on_screen(int working, int* screen_x, int* screen_y)
{
    struct EditorPickHit hit;
    RECT rect = { 0, 0, EDITOR_VRAM_WIDTH, EDITOR_VRAM_HEIGHT };
    int ofs_x = cur_draw_info->drawenv.ofs[0], ofs_y = cur_draw_info->drawenv.ofs[1];
    flatten_frame();
    StoreImage(&rect, (u_long*)preview_vram);
    for (int y = 0; y < 240; y += 4) {
        for (int x = 0; x < 320; x += 4) {
            editor_pick(frame_packets, frame_packet_count, ofs_x + x, ofs_y + y, ofs_x, ofs_y,
                cur_draw_info->drawenv.tpage, preview_vram, &hit);
            if (hit.found && hit.textured && hit.clut >= 0 && editor_palette_from_clut((unsigned)hit.clut, palettes.working_palettes) == working) {
                *screen_x = x;
                *screen_y = y;
                return 1;
            }
        }
    }
    return 0;
}

static void process_palette_requests(void)
{
    if (!pick_requested && !selection.requested)
        return;
    flatten_frame();
    if (pick_requested) {
        struct EditorPickHit hit;
        RECT rect = { 0, 0, EDITOR_VRAM_WIDTH, EDITOR_VRAM_HEIGHT };
        int disp_x = cur_draw_info->drawenv.ofs[0], disp_y = cur_draw_info->drawenv.ofs[1];
        pick_requested = 0;
        StoreImage(&rect, (u_long*)preview_vram);
        editor_pick(frame_packets, frame_packet_count, disp_x + pick_x, disp_y + pick_y,
            cur_draw_info->drawenv.ofs[0], cur_draw_info->drawenv.ofs[1],
            cur_draw_info->drawenv.tpage, preview_vram, &hit);
        pick.found = hit.found;
        pick.textured = hit.textured;
        pick.clut = hit.clut;
        pick.working = hit.clut >= 0 ? editor_palette_from_clut((unsigned)hit.clut, palettes.working_palettes) : -1;
        pick.x0 = hit.x0 - disp_x;
        pick.y0 = hit.y0 - disp_y;
        pick.x1 = hit.x1 - disp_x;
        pick.y1 = hit.y1 - disp_y;
        pick.match_count = pick.working >= 0 ? editor_palette_resolve_working(&palettes, pick.working, pick.matches,
                               EDITOR_PALETTE_MAX_MATCHES)
                                             : 0;
        if (!hit.found)
            snprintf(pick.message, sizeof(pick.message), "Nothing is drawn there");
        else if (!hit.textured)
            snprintf(pick.message, sizeof(pick.message), "Untextured shape: it has no palette");
        else if (hit.clut < 0)
            snprintf(pick.message, sizeof(pick.message), "Direct-colour texture: it has no palette");
        else if (pick.working < 0)
            snprintf(pick.message, sizeof(pick.message),
                "CLUT %04X (VRAM %d,%d) is not one of the tracked palettes",
                (unsigned)hit.clut, (hit.clut & 63) * 16, (hit.clut >> 6) & 511);
        else if (pick.match_count == 0)
            snprintf(pick.message, sizeof(pick.message),
                "Working palette %d is being changed by an effect; pick again, or choose it below",
                pick.working);
        else
            pick.message[0] = 0;
        pick.revision++;
        fprintf(stderr, "MMX4 editor: pick %d,%d -> clut %04X working %d matches %d\n",
            pick_x, pick_y, (unsigned)(hit.clut & 0xffff), pick.working, pick.match_count);
    }
    if (selection.requested) {
        selection.requested = 0;
        if (selection.source >= 0 && selection.source < palettes.count)
            palette_usage(selection.source, selection.palette, &selection.working_copies,
                &selection.tile_users, &selection.draw_users);
    }
}

int mmx4_editor_palette_pick(int screen_x, int screen_y)
{
    if (!editor.ready)
        return 0;
    pick_requested = 1;
    pick_x = screen_x;
    pick_y = screen_y;
    return 1;
}

const struct EditorPalettePick* mmx4_editor_palette_pick_result(void) { return &pick; }
int mmx4_editor_palette_source_count(void) { return palettes.count; }
int mmx4_editor_palette_edit_count(void) { return editor_palette_edit_count(&palettes); }

int mmx4_editor_palette_copies(int source, int palette, struct EditorPaletteRef* out, int capacity)
{
    const uint16_t* colors;
    int nonzero = 0;
    if (source < 0 || source >= palettes.count || palette < 0 || (uint32_t)(palette + 1) * EDITOR_PALETTE_COLORS > palettes.sources[source].colors)
        return 0;
    colors = palettes.sources[source].edited + palette * EDITOR_PALETTE_COLORS;
    for (int i = 0; i < EDITOR_PALETTE_COLORS; i++)
        nonzero |= colors[i];
    if (!nonzero)
        return 0;
    return editor_palette_match(&palettes, colors, source, palette, out, capacity);
}

int mmx4_editor_palette_live_color(int source, int color, int* value)
{
    if (source < 0 || source >= palettes.count || color < 0 || (uint32_t)color >= palettes.sources[source].colors || !palettes.sources[source].live)
        return 0;
    *value = palettes.sources[source].live[color];
    return 1;
}

int mmx4_editor_palette_info(int source_index, int palette, struct EditorPaletteInfo* info)
{
    const struct EditorPaletteSource* source;
    if (!info || source_index < 0 || source_index >= palettes.count)
        return 0;
    source = &palettes.sources[source_index];
    if (palette < 0 || (uint32_t)(palette + 1) * EDITOR_PALETTE_COLORS > source->colors)
        return 0;
    memset(info, 0, sizeof(*info));
    info->kind = source->kind;
    info->slot = source->slot;
    info->file_index = source->file_index;
    info->palettes = (int)(source->colors / EDITOR_PALETTE_COLORS);
    snprintf(info->file, sizeof(info->file), "%s", source->file);
    info->lba = source->lba;
    info->file_offset = source->offset + (uint32_t)palette * EDITOR_PALETTE_COLORS * 2;
    memcpy(info->colors, source->edited + palette * EDITOR_PALETTE_COLORS, sizeof(info->colors));
    memcpy(info->original, source->pristine + palette * EDITOR_PALETTE_COLORS,
        sizeof(info->original));
    info->live = source->live != NULL;
    if (selection.source != source_index || selection.palette != palette) {
        selection.source = source_index;
        selection.palette = palette;
        selection.working_copies = selection.tile_users = selection.draw_users = -1;
    }
    selection.requested = 1;
    info->working_copies = selection.working_copies;
    info->tile_users = selection.tile_users;
    info->draw_users = selection.draw_users;
    return 1;
}

int mmx4_editor_palette_set(int source, int color, int value, int merge, int group)
{
    struct Request* request;
    if (value < 0 || value > 0xffff)
        return 0;
    request = enqueue(EDITOR_ACTION_PALETTE);
    if (!request)
        return 0;
    request->args[0] = source;
    request->args[1] = color;
    request->args[2] = value;
    request->args[3] = merge;
    request->args[4] = group;
    return 1;
}

int mmx4_editor_palette_save(const char* directory)
{
    struct EditorAction action = { .kind = EDITOR_ACTION_PALETTE_SAVE, .directory = directory };
    return editor.ready && editor_action_apply(&editor.model, &game_host, &action, editor.error, sizeof(editor.error));
}

int mmx4_editor_palette_load(const char* directory)
{
    struct Request* request;
    if (!directory || !*directory || strlen(directory) >= sizeof(editor.queue[0].directory)) {
        set_error("Invalid project directory");
        return 0;
    }
    request = enqueue(EDITOR_ACTION_PALETTE_LOAD);
    if (!request)
        return 0;
    memcpy(request->directory, directory, strlen(directory) + 1);
    return 1;
}

int mmx4_editor_palette_shared_summary(char* text, size_t capacity)
{
    size_t used = 0;
    int lines = 0;
    if (!text || !capacity)
        return 0;
    text[0] = 0;
    for (int s = 0; s < palettes.count; s++) {
        const struct EditorPaletteSource* source = &palettes.sources[s];
        for (uint32_t p = 0; p < source->colors / EDITOR_PALETTE_COLORS; p++) {
            int copies, tiles, draws, edited = 0;
            for (int c = 0; c < EDITOR_PALETTE_COLORS; c++)
                edited |= source->edited[p * 16 + c] != source->pristine[p * 16 + c];
            if (!edited || !source->live)
                continue;
            palette_usage(s, (int)p, &copies, &tiles, &draws);
            if (copies <= 1 && tiles == 0 && draws <= 1)
                continue;
            int written = snprintf(text + used, capacity - used,
                "%s palette %u: %d slot(s), %d stage tile(s), %d on-screen draw(s)\n",
                source->file, (unsigned)p, copies, tiles, draws);
            if (written < 0 || (size_t)written >= capacity - used)
                return lines;
            used += (size_t)written;
            lines++;
        }
    }
    return lines;
}
