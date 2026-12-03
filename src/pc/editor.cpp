#include "editor.h"
#include "editor_data.h"

#include <psyz/overlay.h>
#include <psyz/overlay_sdl3_gpu.h>
#include <imgui.h>
#include <imgui_impl_sdl3.h>
#include <imgui_impl_sdlgpu3.h>
#include <cstdio>
#include <string>
#include <cstdlib>
#include <cstring>
#include <cstdint>

static ImGuiContext* context;
static bool editing;
static bool capture_keyboard;
static SDL_Rect game_rect;
static int screen_id;
static int object_type;
static int object_id = 3;
static int object_subtype;
static int selected_object = -1;
static int property_index = -1, property_x, property_y, property_type, property_id, property_subtype;
static int gesture;
static bool show_collision;
static char project_dir[512] = "editor-project";
static char notice[160];
static SDL_GPUDevice* gpu_device;
static SDL_GPUTexture* preview_texture[EDITOR_PREVIEW_SLOTS];
static SDL_GPUTransferBuffer* preview_transfer[EDITOR_PREVIEW_SLOTS];
static unsigned preview_uploaded_revision[EDITOR_PREVIEW_SLOTS];
static SDL_GPUTexture* screen_texture[EDITOR_PREVIEW_SLOTS];
static SDL_GPUTransferBuffer* screen_transfer[EDITOR_PREVIEW_SLOTS];
static unsigned screen_uploaded_revision[EDITOR_PREVIEW_SLOTS];
static int catalog_selection = -1;
static int ui_stage = -1, ui_substage = -1;
static int palette_source = -1, palette_number, palette_color = 1;
static unsigned palette_pick_seen;
static bool palette_drag_sent, palette_link = true;
static int palette_group;
static int ui_rgb_pending = -1;
static char palette_summary[1024];

static const int GESTURE_PALETTE = 4;

static ImVec4 psx_color(uint16_t color)
{
    return ImVec4((color & 31) / 31.0f, ((color >> 5) & 31) / 31.0f,
        ((color >> 10) & 31) / 31.0f, 1.0f);
}

static const char* palette_role(const EditorPaletteInfo& info)
{
    if (info.kind == EDITOR_PALETTE_EXE)
        return "executable palette block";
    if (info.slot == 5)
        return "stage working palette";
    if (info.slot == 9)
        return "player palette bank";
    return "palette";
}

static void draw_palette_panel()
{
    const EditorPalettePick* pick = mmx4_editor_palette_pick_result();
    int count = mmx4_editor_palette_source_count();
    EditorPaletteInfo info;
    if (pick->revision != palette_pick_seen) {
        palette_pick_seen = pick->revision;
        if (pick->match_count > 0) {
            palette_source = pick->matches[0].source;
            palette_number = pick->matches[0].palette;
        }
    }
    ImGui::TextWrapped("Click a sprite or background tile in the game view to pick its palette.");
    if (pick->revision) {
        if (pick->message[0])
            ImGui::TextColored(ImVec4(1.0f, 0.75f, 0.3f, 1.0f), "%s", pick->message);
        else
            ImGui::Text("Picked CLUT %04X: working palette %d", pick->clut & 0xffff,
                pick->working);
        if (pick->match_count > 1) {
            ImGui::Text("These colours are in %d places; choose the one to edit:",
                pick->match_count);
            for (int i = 0; i < pick->match_count; i++) {
                EditorPaletteInfo match;
                if (!mmx4_editor_palette_info(pick->matches[i].source,
                    pick->matches[i].palette, &match))
                    continue;
                char label[128];
                std::snprintf(label, sizeof(label), "%s palette %d##match%d", match.file,
                    pick->matches[i].palette, i);
                if (ImGui::RadioButton(label, palette_source == pick->matches[i].source &&
                    palette_number == pick->matches[i].palette)) {
                    palette_source = pick->matches[i].source;
                    palette_number = pick->matches[i].palette;
                }
            }
        }
    }
    if (count <= 0) {
        ImGui::TextUnformatted("No palettes loaded yet");
        return;
    }
    if (palette_source < 0 || palette_source >= count)
        palette_source = 0;
    if (!mmx4_editor_palette_info(palette_source, 0, &info))
        return;
    char preview[128];
    std::snprintf(preview, sizeof(preview), "%s (%s)", info.file, palette_role(info));
    if (ImGui::BeginCombo("Source", preview)) {
        for (int s = 0; s < count; s++) {
            EditorPaletteInfo item;
            if (!mmx4_editor_palette_info(s, 0, &item))
                continue;
            char label[160];
            std::snprintf(label, sizeof(label), "%s (%s, %d palettes)%s##source%d", item.file,
                palette_role(item), item.palettes, item.live ? "" : " - not loaded", s);
            if (ImGui::Selectable(label, s == palette_source)) {
                palette_source = s;
                palette_number = 0;
            }
        }
        ImGui::EndCombo();
    }
    ImGui::InputInt("Palette##number", &palette_number);
    if (palette_number < 0)
        palette_number = 0;
    if (palette_number >= info.palettes)
        palette_number = info.palettes - 1;
    if (!mmx4_editor_palette_info(palette_source, palette_number, &info))
        return;
    ImGui::Text("%s  (game file #%d, LBA %u)", info.file, info.file_index, info.lba);
    ImGui::Text("Palette %d of %d, bytes 0x%X-0x%X of the file", palette_number,
        info.palettes, info.file_offset, info.file_offset + 31);
    if (!info.live)
        ImGui::TextDisabled("Not loaded right now: edits apply when the game loads it again.");

    for (int c = 0; c < EDITOR_PALETTE_COLORS; c++) {
        ImGui::PushID(c);
        bool edited = info.colors[c] != info.original[c];
        bool selected = c == palette_color;
        if (selected)
            ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(1, 1, 0.2f, 1));
        ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, selected ? 3.0f :
            edited ? 1.0f : 0.0f);
        char label[16];
        std::snprintf(label, sizeof(label), "%d", c);
        if (ImGui::ColorButton(label, psx_color(info.colors[c]),
            ImGuiColorEditFlags_NoAlpha, ImVec2(26, 26)))
            palette_color = c;
        ImGui::PopStyleVar();
        if (selected)
            ImGui::PopStyleColor();
        if (ImGui::IsItemHovered())
            ImGui::SetTooltip("Colour %d: 0x%04X%s", c, info.colors[c],
                edited ? " (edited)" : "");
        ImGui::PopID();
        if (c % 8 != 7)
            ImGui::SameLine();
    }

    uint16_t value = info.colors[palette_color];
    int r = value & 31, g = (value >> 5) & 31, b = (value >> 10) & 31;
    bool stp = (value & 0x8000) != 0;
    bool changed = false, activated = false;
    changed |= ImGui::SliderInt("R", &r, 0, 31);
    activated |= ImGui::IsItemActivated();
    changed |= ImGui::SliderInt("G", &g, 0, 31);
    activated |= ImGui::IsItemActivated();
    changed |= ImGui::SliderInt("B", &b, 0, 31);
    activated |= ImGui::IsItemActivated();
    changed |= ImGui::Checkbox("STP (semi-transparency bit)", &stp);
    activated |= ImGui::IsItemActivated();
    if (ui_rgb_pending >= 0) {
        r = ui_rgb_pending & 31;
        g = (ui_rgb_pending >> 5) & 31;
        b = (ui_rgb_pending >> 10) & 31;
        ui_rgb_pending = -1;
        changed = activated = true;
    }
    EditorPaletteRef copies[EDITOR_PALETTE_MAX_MATCHES];
    EditorPaletteRef targets[EDITOR_PALETTE_MAX_MATCHES];
    int copy_count = mmx4_editor_palette_copies(palette_source, palette_number, copies,
        EDITOR_PALETTE_MAX_MATCHES);
    int target_count = 0;
    if (copy_count > 1) {
        char label[64];
        std::snprintf(label, sizeof(label), "Edit all %d identical copies", copy_count);
        ImGui::Checkbox(label, &palette_link);
        if (ImGui::IsItemHovered()) {
            std::string list;
            for (int i = 0; i < copy_count; i++) {
                EditorPaletteInfo copy_info;
                if (mmx4_editor_palette_info(copies[i].source, copies[i].palette, &copy_info))
                    list += std::string(copy_info.file) + " palette " +
                        std::to_string(copies[i].palette) + "\n";
            }
            ImGui::SetTooltip("%s", list.c_str());
        }
    }
    if (copy_count > 1 && palette_link) {
        for (int i = 0; i < copy_count; i++)
            targets[target_count++] = copies[i];
    } else {
        targets[target_count++] = EditorPaletteRef{palette_source, palette_number};
    }
    if (activated) {
        palette_drag_sent = false;
        palette_group++;
    }
    if (changed) {
        int updated = r | (g << 5) | (b << 10) | (stp ? 0x8000 : 0);
        for (int i = 0; i < target_count; i++)
            if (!mmx4_editor_palette_set(targets[i].source,
                targets[i].palette * EDITOR_PALETTE_COLORS + palette_color, updated,
                palette_drag_sent ? 1 : 0, target_count > 1 ? palette_group : 0))
                std::snprintf(notice, sizeof(notice), "%s", mmx4_editor_error());
        palette_drag_sent = true;
    }
    ImGui::Text("Colour %d = 0x%04X (bytes %02X %02X), original 0x%04X", palette_color,
        value, value & 0xff, value >> 8, info.original[palette_color]);
    if (value == 0)
        ImGui::TextColored(ImVec4(1.0f, 0.75f, 0.3f, 1.0f),
            "0x0000 draws as transparent; set STP for opaque black.");
    if (value != info.original[palette_color] && ImGui::Button("Revert colour")) {
        palette_group++;
        for (int i = 0; i < target_count; i++)
            mmx4_editor_palette_set(targets[i].source,
                targets[i].palette * EDITOR_PALETTE_COLORS + palette_color,
                info.original[palette_color], 0, target_count > 1 ? palette_group : 0);
    }

    if (info.working_copies >= 0) {
        ImGui::Text("Shown by %d working slot(s): %d stage tile(s), %d draw(s) this frame",
            info.working_copies, info.tile_users, info.draw_users);
        if (info.working_copies > 1 || info.tile_users > 0)
            ImGui::TextColored(ImVec4(1.0f, 0.75f, 0.3f, 1.0f),
                "Shared palette: other sprites or tiles use these colours and change too.");
    }
    ImGui::Separator();
    ImGui::Text("%d colour(s) edited", mmx4_editor_palette_edit_count());
    if (ImGui::Button("Save palette patch")) {
        char shared[768];
        int lines = mmx4_editor_palette_shared_summary(shared, sizeof(shared));
        if (!mmx4_editor_palette_save(project_dir)) {
            std::snprintf(notice, sizeof(notice), "%s", mmx4_editor_error());
            palette_summary[0] = 0;
        } else {
            std::snprintf(notice, sizeof(notice), "Saved %s/palettes.mmx4pal", project_dir);
            if (lines)
                std::snprintf(palette_summary, sizeof(palette_summary),
                    "Shared palettes in this patch:\n%s", shared);
            else
                palette_summary[0] = 0;
        }
    }
    ImGui::SameLine();
    if (ImGui::Button("Load palette patch")) {
        if (!mmx4_editor_palette_load(project_dir))
            std::snprintf(notice, sizeof(notice), "%s", mmx4_editor_error());
        else
            std::snprintf(notice, sizeof(notice), "Loading %s/palettes.mmx4pal", project_dir);
    }
    if (palette_summary[0])
        ImGui::TextColored(ImVec4(1.0f, 0.75f, 0.3f, 1.0f), "%s", palette_summary);
    ImGui::TextWrapped("Write the patch into the disc with tools/editor/palette_patch.py.");
}

static bool mouse_world(const struct EditorState& state, int* x, int* y)
{
    ImVec2 mouse = ImGui::GetMousePos();
    if (game_rect.w <= 0 || game_rect.h <= 0 || mouse.x < game_rect.x ||
        mouse.x >= game_rect.x + game_rect.w || mouse.y < game_rect.y ||
        mouse.y >= game_rect.y + game_rect.h || ImGui::GetIO().WantCaptureMouse)
        return false;
    *x = state.camera_x + (int)((mouse.x - game_rect.x) * 320.0f / game_rect.w);
    *y = state.camera_y + (int)((mouse.y - game_rect.y) * 240.0f / game_rect.h);
    return true;
}

static int object_at(const struct EditorState& state, int x, int y)
{
    const EditorObject* objects = mmx4_editor_objects();
    int found = -1, distance = 21 * 21;
    for (int i = 0; i < state.normal_count; i++) {
        if (objects[i].flags & 0x80)
            continue;
        int dx = objects[i].x - x, dy = objects[i].y - y;
        int squared = dx * dx + dy * dy;
        if (squared < distance) {
            found = i;
            distance = squared;
        }
    }
    return found;
}

static void draw_game_overlay(const struct EditorState& state)
{
    ImDrawList* list = ImGui::GetForegroundDrawList();
    const EditorObject* objects = mmx4_editor_objects();
    const float sx = game_rect.w / 320.0f, sy = game_rect.h / 240.0f;
    const int left = state.camera_x / 256, top = state.camera_y / 256;
    list->PushClipRect(ImVec2((float)game_rect.x, (float)game_rect.y),
        ImVec2((float)(game_rect.x + game_rect.w), (float)(game_rect.y + game_rect.h)), true);
    for (int x = left; x <= left + 2; x++) {
        float px = game_rect.x + (x * 256 - state.camera_x) * sx;
        list->AddLine(ImVec2(px, (float)game_rect.y), ImVec2(px, (float)(game_rect.y + game_rect.h)), IM_COL32(255, 220, 70, 110));
    }
    for (int y = top; y <= top + 2; y++) {
        float py = game_rect.y + (y * 256 - state.camera_y) * sy;
        list->AddLine(ImVec2((float)game_rect.x, py), ImVec2((float)(game_rect.x + game_rect.w), py), IM_COL32(255, 220, 70, 110));
    }
    if (show_collision) {
        int tx0 = state.camera_x / 16, ty0 = state.camera_y / 16;
        for (int ty = ty0; ty < ty0 + 16; ty++) {
            for (int tx = tx0; tx < tx0 + 21; tx++) {
                if (!mmx4_editor_collision_at(tx * 16, ty * 16))
                    continue;
                float x1 = game_rect.x + (tx * 16 - state.camera_x) * sx;
                float y1 = game_rect.y + (ty * 16 - state.camera_y) * sy;
                float x2 = x1 + 16 * sx, y2 = y1 + 16 * sy;
                if (x2 <= game_rect.x || y2 <= game_rect.y ||
                    x1 >= game_rect.x + game_rect.w || y1 >= game_rect.y + game_rect.h)
                    continue;
                list->AddRectFilled(ImVec2(x1, y1), ImVec2(x2, y2), IM_COL32(255, 60, 30, 58));
            }
        }
    }
    for (int i = 0; i < state.normal_count; i++) {
        if (objects[i].flags & 0x80)
            continue;
        float px = game_rect.x + (objects[i].x - state.camera_x) * sx;
        float py = game_rect.y + (objects[i].y - state.camera_y) * sy;
        if (px < game_rect.x || px >= game_rect.x + game_rect.w ||
            py < game_rect.y || py >= game_rect.y + game_rect.h)
            continue;
        ImU32 color = i == selected_object ? IM_COL32(255, 255, 40, 255) : IM_COL32(255, 70, 70, 220);
        list->AddCircleFilled(ImVec2(px, py), i == selected_object ? 7.0f : 5.0f, color);
        list->AddCircle(ImVec2(px, py), 8.0f, IM_COL32(0, 0, 0, 220));
    }
    const EditorPalettePick* pick = mmx4_editor_palette_pick_result();
    if (gesture == GESTURE_PALETTE && pick->revision && pick->found) {
        ImVec2 a(game_rect.x + pick->x0 * sx, game_rect.y + pick->y0 * sy);
        ImVec2 b(game_rect.x + pick->x1 * sx, game_rect.y + pick->y1 * sy);
        list->AddRect(a, b, IM_COL32(80, 255, 255, 230), 0, 0, 2);
    }
    list->PopClipRect();
}

static void draw_cursor_preview(const struct EditorState& state, int world_x, int world_y)
{
    ImDrawList* list = ImGui::GetForegroundDrawList();
    ImVec2 mouse = ImGui::GetMousePos();
    float sx = game_rect.w / 320.0f, sy = game_rect.h / 240.0f;
    if (gesture == 0) {
        if (world_x < 0 || world_y < 0 || world_x >= state.width * 256 ||
            world_y >= state.height * 256)
            return;
        mmx4_editor_screen_preview_request(0, screen_id);
        float x = game_rect.x + ((world_x / 256) * 256 - state.camera_x) * sx;
        float y = game_rect.y + ((world_y / 256) * 256 - state.camera_y) * sy;
        ImVec2 a(x, y), b(x + 256 * sx, y + 256 * sy);
        list->PushClipRect(ImVec2((float)game_rect.x, (float)game_rect.y),
            ImVec2((float)(game_rect.x + game_rect.w),
                (float)(game_rect.y + game_rect.h)), true);
        if (screen_texture[0] && mmx4_editor_screen_preview_pixels(0))
            list->AddImage((ImTextureID)(intptr_t)screen_texture[0], a, b,
                ImVec2(0, 0), ImVec2(1, 1), IM_COL32(255, 255, 255, 145));
        list->AddRect(a, b, IM_COL32(255, 225, 70, 230), 0, 0, 2);
        list->PopClipRect();
        return;
    }
    int index = gesture == 2 ? selected_object : -1;
    if (gesture == 1)
        mmx4_editor_preview_request(0, -1, object_type, object_id, object_subtype);
    else if (gesture == 2 && index >= 0)
        mmx4_editor_preview_request(0, index, 0, 0, 0);
    else
        return;
    list->PushClipRect(ImVec2((float)game_rect.x, (float)game_rect.y),
        ImVec2((float)(game_rect.x + game_rect.w), (float)(game_rect.y + game_rect.h)), true);
    if (preview_texture[0] && mmx4_editor_preview_pixels(0)) {
        ImVec2 top_left(mouse.x - 128 * sx, mouse.y - 128 * sy);
        ImVec2 bottom_right(top_left.x + EDITOR_SPRITE_SIZE * sx,
            top_left.y + EDITOR_SPRITE_SIZE * sy);
        list->AddImage((ImTextureID)(intptr_t)preview_texture[0],
            top_left, bottom_right, ImVec2(0, 0), ImVec2(1, 1),
            IM_COL32(255, 255, 255, 135));
    } else {
        list->AddCircleFilled(mouse, 12 * sx, IM_COL32(255, 190, 60, 90));
        list->AddCircle(mouse, 12 * sx, IM_COL32(255, 225, 100, 220), 0, 2);
    }
    list->AddLine(ImVec2(mouse.x - 5, mouse.y), ImVec2(mouse.x + 5, mouse.y),
        IM_COL32(255, 255, 255, 180));
    list->AddLine(ImVec2(mouse.x, mouse.y - 5), ImVec2(mouse.x, mouse.y + 5),
        IM_COL32(255, 255, 255, 180));
    list->PopClipRect();
}

static void draw_screen_picker(int screen_count)
{
    if (screen_count <= 0)
        return;
    if (screen_id < 0 || screen_id >= screen_count)
        screen_id = 0;
    if (ImGui::Button("< Previous##screen"))
        screen_id = editor_screen_wrap(screen_id, -1, screen_count);
    ImGui::SameLine();
    ImGui::Text("Screen %d / %d", screen_id, screen_count - 1);
    ImGui::SameLine();
    if (ImGui::Button("Next >##screen"))
        screen_id = editor_screen_wrap(screen_id, 1, screen_count);
    ImGui::BeginChild("Screen picker", ImVec2(0, 132), true,
        ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
    if (ImGui::IsWindowHovered() && ImGui::GetIO().MouseWheel != 0) {
        int direction = ImGui::GetIO().MouseWheel > 0 ? -1 : 1;
        screen_id = editor_screen_wrap(screen_id, direction, screen_count);
    }
    for (int offset = -2; offset <= 2; offset++) {
        int slot = offset + 3;
        int item = editor_screen_wrap(screen_id, offset, screen_count);
        mmx4_editor_screen_preview_request(slot, item);
        ImGui::PushID(slot);
        ImGui::BeginGroup();
        ImGui::Text("%+d", offset);
        if (offset == 0)
            ImGui::PushStyleColor(ImGuiCol_Button,
                ImVec4(0.42f, 0.36f, 0.12f, 0.9f));
        if (screen_texture[slot] && mmx4_editor_screen_preview_pixels(slot)) {
            if (ImGui::ImageButton("screen", (ImTextureID)(intptr_t)screen_texture[slot],
                ImVec2(76, 76)))
                screen_id = item;
        } else {
            ImGui::Dummy(ImVec2(76, 76));
        }
        if (offset == 0)
            ImGui::PopStyleColor();
        char label[24];
        std::snprintf(label, sizeof(label), "Screen %d", item);
        if (ImGui::Button(label, ImVec2(76, 0)))
            screen_id = item;
        ImGui::EndGroup();
        ImGui::PopID();
        if (offset < 2)
            ImGui::SameLine();
    }
    ImGui::EndChild();
}

static void draw_object_picker()
{
    int count = mmx4_editor_catalog_count();
    if (count <= 0) {
        ImGui::TextUnformatted("No placeable objects in this stage");
        return;
    }
    if (catalog_selection < 0 || catalog_selection >= count) {
        catalog_selection = mmx4_editor_catalog_index(object_type, object_id,
            object_subtype);
        if (catalog_selection < 0)
            catalog_selection = 0;
    }
    if (ImGui::Button("< Previous"))
        catalog_selection = (catalog_selection + count - 1) % count;
    ImGui::SameLine();
    ImGui::Text("Object %d / %d", catalog_selection + 1, count);
    ImGui::SameLine();
    if (ImGui::Button("Next >"))
        catalog_selection = (catalog_selection + 1) % count;
    ImGui::BeginChild("Object picker", ImVec2(0, 146), true,
        ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
    if (ImGui::IsWindowHovered() && ImGui::GetIO().MouseWheel != 0) {
        int direction = ImGui::GetIO().MouseWheel > 0 ? -1 : 1;
        catalog_selection = (catalog_selection + count + direction) % count;
    }
    for (int offset = -2; offset <= 2; offset++) {
        int slot = offset + 3;
        int item_index = (catalog_selection + count + offset % count) % count;
        struct EditorObject object;
        if (!mmx4_editor_catalog_get(item_index, &object))
            continue;
        mmx4_editor_preview_request(slot, -1, object.type, object.id,
            object.subtype);
        ImGui::PushID(slot);
        ImGui::BeginGroup();
        ImGui::Text("%+d", offset);
        struct EditorSpriteBounds bounds;
        if (preview_texture[slot] && mmx4_editor_preview_bounds(slot, &bounds)) {
            if (offset == 0)
                ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.42f, 0.36f, 0.12f, 0.9f));
            if (ImGui::ImageButton("sprite", (ImTextureID)(intptr_t)preview_texture[slot],
                ImVec2(76, 76),
                ImVec2(bounds.x0 / 320.0f, bounds.y0 / 320.0f),
                ImVec2(bounds.x1 / 320.0f, bounds.y1 / 320.0f)))
                catalog_selection = item_index;
            if (offset == 0)
                ImGui::PopStyleColor();
        } else {
            ImGui::Dummy(ImVec2(76, 76));
            ImGui::TextDisabled("No sprite");
        }
        char label[32];
        std::snprintf(label, sizeof(label), "%d:%d:%d", object.type,
            object.id, object.subtype);
        if (ImGui::Button(label, ImVec2(76, 0)))
            catalog_selection = item_index;
        ImGui::EndGroup();
        ImGui::PopID();
        if (offset < 2)
            ImGui::SameLine();
    }
    ImGui::EndChild();
    struct EditorObject selected;
    if (mmx4_editor_catalog_get(catalog_selection, &selected)) {
        object_type = selected.type;
        object_id = selected.id;
        object_subtype = selected.subtype;
    }
}

static void on_event(const SDL_Event* event)
{
    if (event->type == SDL_EVENT_KEY_DOWN && !event->key.repeat &&
        event->key.scancode == SDL_SCANCODE_F1) {
        editing = !editing;
        std::fprintf(stderr, "MMX4 editor: %s mode\n", editing ? "Edit" : "Play");
    }
    if (context)
        ImGui_ImplSDL3_ProcessEvent(event);
}

static void on_init(SDL_Window* window, SDL_GPUDevice* device)
{
    gpu_device = device;
    IMGUI_CHECKVERSION();
    context = ImGui::CreateContext();
    ImGui_ImplSDL3_InitForSDLGPU(window);
    ImGui_ImplSDLGPU3_InitInfo info;
    info.Device = device;
    info.ColorTargetFormat = SDL_GetGPUSwapchainTextureFormat(device, window);
    ImGui_ImplSDLGPU3_Init(&info);
    for (int i = 0; i < EDITOR_PREVIEW_SLOTS; i++) {
        SDL_GPUTextureCreateInfo texture_info = {};
        texture_info.type = SDL_GPU_TEXTURETYPE_2D;
        texture_info.format = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM;
        texture_info.usage = SDL_GPU_TEXTUREUSAGE_SAMPLER;
        texture_info.width = EDITOR_SPRITE_SIZE;
        texture_info.height = EDITOR_SPRITE_SIZE;
        texture_info.layer_count_or_depth = 1;
        texture_info.num_levels = 1;
        preview_texture[i] = SDL_CreateGPUTexture(device, &texture_info);
        SDL_GPUTransferBufferCreateInfo transfer_info = {};
        transfer_info.usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD;
        transfer_info.size = EDITOR_SPRITE_SIZE * EDITOR_SPRITE_SIZE * 4;
        preview_transfer[i] = SDL_CreateGPUTransferBuffer(device, &transfer_info);
        texture_info.width = EDITOR_SCREEN_SIZE;
        texture_info.height = EDITOR_SCREEN_SIZE;
        screen_texture[i] = SDL_CreateGPUTexture(device, &texture_info);
        transfer_info.size = EDITOR_SCREEN_SIZE * EDITOR_SCREEN_SIZE * 4;
        screen_transfer[i] = SDL_CreateGPUTransferBuffer(device, &transfer_info);
    }
}

static void on_frame()
{
    if (!context)
        return;
    ImGui_ImplSDLGPU3_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();
    SDL_Rect pixels = Psyz_OverlayGameRect_SDL3GPU();
    ImVec2 scale = ImGui::GetIO().DisplayFramebufferScale;
    if (scale.x <= 0) scale.x = 1;
    if (scale.y <= 0) scale.y = 1;
    game_rect = SDL_Rect{(int)(pixels.x / scale.x), (int)(pixels.y / scale.y),
        (int)(pixels.w / scale.x), (int)(pixels.h / scale.y)};
    if (editing) {
        EditorState state = mmx4_editor_state();
        if (state.ready && (ui_stage != state.stage || ui_substage != state.substage)) {
            ui_stage = state.stage;
            ui_substage = state.substage;
            screen_id = 0;
            catalog_selection = -1;
            selected_object = property_index = -1;
            gesture = 0;
            notice[0] = 0;
        }
        ImGui::SetNextWindowPos(ImVec2(12, 12), ImGuiCond_FirstUseEver);
        ImGui::SetNextWindowSize(ImVec2(535, 0), ImGuiCond_FirstUseEver);
        if (ImGui::Begin("MMX4 Stage Editor")) {
            if (ImGui::Button("Play (F1)"))
                editing = false;
            if (!state.ready) {
                ImGui::TextWrapped("Waiting for playable stage %d-%d.",
                    state.stage, state.substage);
            } else {
                ImGui::Text("Stage %d-%d  Checkpoint %d  Revision %d",
                    state.stage, state.substage, state.checkpoint, state.revision);
                ImGui::Text("Camera %d,%d  Player %d,%d", state.camera_x, state.camera_y, state.player_x, state.player_y);
                ImGui::Separator();
                ImGui::RadioButton("Paint", &gesture, 0); ImGui::SameLine();
                ImGui::RadioButton("Place", &gesture, 1); ImGui::SameLine();
                ImGui::RadioButton("Move", &gesture, 2); ImGui::SameLine();
                ImGui::RadioButton("Delete", &gesture, 3); ImGui::SameLine();
                ImGui::RadioButton("Palette##mode", &gesture, GESTURE_PALETTE);
                ImGui::Checkbox("Collision overlay", &show_collision);
                if (gesture == 0) draw_screen_picker(state.screen_count);
                else if (gesture == GESTURE_PALETTE) draw_palette_panel();
                else draw_object_picker();
                ImGui::Text("Selected object: %d", selected_object);
                if (selected_object >= 0 && selected_object < state.normal_count) {
                    const EditorObject& obj = mmx4_editor_objects()[selected_object];
                    if (property_index != selected_object) {
                        property_index = selected_object;
                        property_x = obj.x; property_y = obj.y;
                        property_type = obj.type; property_id = obj.id;
                        property_subtype = obj.subtype;
                    }
                    ImGui::Text("Record flags: 0x%02X", obj.flags);
                    ImGui::InputInt("X", &property_x); ImGui::InputInt("Y", &property_y);
                    ImGui::InputInt("Type", &property_type);
                    ImGui::InputInt("ID", &property_id);
                    ImGui::InputInt("Variant", &property_subtype);
                    if (ImGui::Button("Apply object properties")) {
                        if (!mmx4_editor_set_object(selected_object, property_x, property_y,
                            property_type, property_id, property_subtype))
                            snprintf(notice, sizeof(notice), "%s", mmx4_editor_error());
                    }
                } else property_index = -1;
                if (state.can_undo && ImGui::Button("Undo")) mmx4_editor_undo();
                ImGui::SameLine();
                if (state.can_redo && ImGui::Button("Redo")) mmx4_editor_redo();
                if (ImGui::Button("Spawn now")) mmx4_editor_spawn_now();
                if (ImGui::Button("Restart from checkpoint")) {
                    mmx4_editor_restart();
                    editing = false;
                }
                ImGui::InputText("Project directory", project_dir, sizeof(project_dir));
                if (ImGui::Button("Save")) {
                    if (!mmx4_editor_save(project_dir)) snprintf(notice, sizeof(notice), "%s", mmx4_editor_error());
                    else snprintf(notice, sizeof(notice), "Saved stage %d-%d",
                        state.stage, state.substage);
                }
                ImGui::SameLine();
                if (ImGui::Button("Load")) {
                    if (!mmx4_editor_load(project_dir)) snprintf(notice, sizeof(notice), "%s", mmx4_editor_error());
                    else snprintf(notice, sizeof(notice), "Loading stage %d-%d",
                        state.stage, state.substage);
                }
                if (mmx4_editor_error()[0]) snprintf(notice, sizeof(notice), "%s", mmx4_editor_error());
                if (notice[0]) ImGui::TextWrapped("%s", notice);
                ImGui::TextWrapped("Click the game view to edit. Move: click an object, then its destination. Objects respawn near the camera after changes.");
            }
        }
        ImGui::End();
        if (state.ready && editing) {
            draw_game_overlay(state);
            int world_x, world_y;
            if (mouse_world(state, &world_x, &world_y)) {
                draw_cursor_preview(state, world_x, world_y);
                if (ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
                    if (gesture == 0) mmx4_editor_paint(world_x / 256, world_y / 256, screen_id);
                    else if (gesture == 1 && !mmx4_editor_place(world_x, world_y, object_type, object_id, object_subtype))
                        snprintf(notice, sizeof(notice), "%s", mmx4_editor_error());
                    else if (gesture == 2) {
                        if (selected_object < 0) selected_object = object_at(state, world_x, world_y);
                        else { mmx4_editor_move(selected_object, world_x, world_y); selected_object = -1; }
                    } else if (gesture == 3) {
                        int index = object_at(state, world_x, world_y);
                        if (index >= 0) mmx4_editor_delete(index);
                    } else if (gesture == GESTURE_PALETTE) {
                        mmx4_editor_palette_pick(world_x - state.camera_x,
                            world_y - state.camera_y);
                    }
                }
            }
        }
    }
    capture_keyboard = editing || ImGui::GetIO().WantCaptureKeyboard;
    ImGui::Render();
}

static void on_prepare(SDL_GPUCommandBuffer* cmd)
{
    if (context) {
        for (int i = 0; i < EDITOR_PREVIEW_SLOTS; i++) {
            unsigned revision = mmx4_editor_preview_revision(i);
            const uint8_t* pixels = mmx4_editor_preview_pixels(i);
            if (!preview_texture[i] || !preview_transfer[i] || !pixels ||
                revision == preview_uploaded_revision[i])
                continue;
            void* mapped = SDL_MapGPUTransferBuffer(gpu_device, preview_transfer[i], true);
            if (mapped) {
                std::memcpy(mapped, pixels,
                    EDITOR_SPRITE_SIZE * EDITOR_SPRITE_SIZE * 4);
                SDL_UnmapGPUTransferBuffer(gpu_device, preview_transfer[i]);
                SDL_GPUCopyPass* copy = SDL_BeginGPUCopyPass(cmd);
                SDL_GPUTextureTransferInfo source = {};
                source.transfer_buffer = preview_transfer[i];
                source.pixels_per_row = EDITOR_SPRITE_SIZE;
                source.rows_per_layer = EDITOR_SPRITE_SIZE;
                SDL_GPUTextureRegion target = {};
                target.texture = preview_texture[i];
                target.w = EDITOR_SPRITE_SIZE;
                target.h = EDITOR_SPRITE_SIZE;
                target.d = 1;
                SDL_UploadToGPUTexture(copy, &source, &target, false);
                SDL_EndGPUCopyPass(copy);
                preview_uploaded_revision[i] = revision;
            }
        }
        for (int i = 0; i < EDITOR_PREVIEW_SLOTS; i++) {
            unsigned revision = mmx4_editor_screen_preview_revision(i);
            const uint8_t* pixels = mmx4_editor_screen_preview_pixels(i);
            if (!screen_texture[i] || !screen_transfer[i] || !pixels ||
                revision == screen_uploaded_revision[i])
                continue;
            void* mapped = SDL_MapGPUTransferBuffer(gpu_device, screen_transfer[i], true);
            if (mapped) {
                std::memcpy(mapped, pixels,
                    EDITOR_SCREEN_SIZE * EDITOR_SCREEN_SIZE * 4);
                SDL_UnmapGPUTransferBuffer(gpu_device, screen_transfer[i]);
                SDL_GPUCopyPass* copy = SDL_BeginGPUCopyPass(cmd);
                SDL_GPUTextureTransferInfo source = {};
                source.transfer_buffer = screen_transfer[i];
                source.pixels_per_row = EDITOR_SCREEN_SIZE;
                source.rows_per_layer = EDITOR_SCREEN_SIZE;
                SDL_GPUTextureRegion target = {};
                target.texture = screen_texture[i];
                target.w = EDITOR_SCREEN_SIZE;
                target.h = EDITOR_SCREEN_SIZE;
                target.d = 1;
                SDL_UploadToGPUTexture(copy, &source, &target, false);
                SDL_EndGPUCopyPass(copy);
                screen_uploaded_revision[i] = revision;
            }
        }
        ImGui_ImplSDLGPU3_PrepareDrawData(ImGui::GetDrawData(), cmd);
    }
}

static void on_render(SDL_GPUCommandBuffer* cmd, SDL_GPURenderPass* pass)
{
    if (context)
        ImGui_ImplSDLGPU3_RenderDrawData(ImGui::GetDrawData(), cmd, pass);
}

static void on_destroy()
{
    if (!context)
        return;
    ImGui_ImplSDLGPU3_Shutdown();
    ImGui_ImplSDL3_Shutdown();
    for (int i = 0; i < EDITOR_PREVIEW_SLOTS; i++) {
        if (preview_transfer[i]) SDL_ReleaseGPUTransferBuffer(gpu_device, preview_transfer[i]);
        if (preview_texture[i]) SDL_ReleaseGPUTexture(gpu_device, preview_texture[i]);
        preview_transfer[i] = nullptr;
        preview_texture[i] = nullptr;
        if (screen_transfer[i]) SDL_ReleaseGPUTransferBuffer(gpu_device, screen_transfer[i]);
        if (screen_texture[i]) SDL_ReleaseGPUTexture(gpu_device, screen_texture[i]);
        screen_transfer[i] = nullptr;
        screen_texture[i] = nullptr;
    }
    ImGui::DestroyContext(context);
    context = nullptr;
}

extern "C" void mmx4_pc_editor_register(void)
{
    Psyz_OverlayInit_SDL3GPU(on_init);
    Psyz_OverlayEvent_SDL3(on_event);
    Psyz_OverlayFrameCB(on_frame);
    Psyz_OverlayPrepare_SDL3GPU(on_prepare);
    Psyz_OverlayRender_SDL3GPU(on_render);
    Psyz_OverlayDestroyCB(on_destroy);
}

extern "C" int mmx4_editor_ui_command(const char* line)
{
    int a, b, c;
    char path[512];
    if (std::strncmp(line, "ui-edit", 7) == 0) {
        EditorState state = mmx4_editor_state();
        if (!state.ready)
            return 0;
        ui_stage = state.stage;
        ui_substage = state.substage;
        screen_id = 0;
        catalog_selection = -1;
        selected_object = property_index = -1;
        editing = true;
        gesture = GESTURE_PALETTE;
    } else if (std::strncmp(line, "ui-play", 7) == 0) {
        editing = false;
    } else if (std::sscanf(line, "ui-color %d", &a) == 1) {
        if (a < 0 || a >= EDITOR_PALETTE_COLORS)
            return 0;
        palette_color = a;
    } else if (std::sscanf(line, "ui-rgb %d %d %d", &a, &b, &c) == 3) {
        ui_rgb_pending = (a & 31) | ((b & 31) << 5) | ((c & 31) << 10);
    } else if (std::sscanf(line, "ui-shot %511s", path) == 1) {
        char command[640];
        std::snprintf(command, sizeof(command), "xwd -root -silent | convert xwd:- '%s'", path);
        return std::system(command) == 0;
    } else {
        return 0;
    }
    return 1;
}

extern "C" int mmx4_pc_editor_frame_boundary(void)
{
    mmx4_editor_tick();
    mmx4_editor_script_tick();
    if (mmx4_editor_wants_play())
        editing = false;
    if (editing)
        mmx4_editor_present_paused();
    return editing;
}
extern "C" int mmx4_pc_editor_mask_keyboard(void) { return capture_keyboard; }
