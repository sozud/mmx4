#include "common.h"
#include "main/stage_object_record_tables.h"

extern struct StageObjectRecord stage_object_records_0_0[];
extern struct StageObjectRecord stage_object_records_0_1[];
extern struct StageObjectRecord stage_object_records_1_0[];
extern struct StageObjectRecord stage_object_records_1_1[];
extern struct StageObjectRecord stage_object_records_2_0[];
extern struct StageObjectRecord stage_object_records_2_1[];
extern struct StageObjectRecord stage_object_records_3_0[];
extern struct StageObjectRecord stage_object_records_3_1[];
extern struct StageObjectRecord stage_object_records_4_0[];
extern struct StageObjectRecord stage_object_records_4_1[];
extern struct StageObjectRecord stage_object_records_5_0[];
extern struct StageObjectRecord stage_object_records_5_1[];
extern struct StageObjectRecord stage_object_records_6_0[];
extern struct StageObjectRecord stage_object_records_6_1[];
extern struct StageObjectRecord stage_object_records_7_0[];
extern struct StageObjectRecord stage_object_records_7_1[];
extern struct StageObjectRecord stage_object_records_8_0[];
extern struct StageObjectRecord stage_object_records_8_1[];
extern struct StageObjectRecord stage_object_records_9_0[];
extern struct StageObjectRecord stage_object_records_10_0[];
extern struct StageObjectRecord stage_object_records_11_0[];
extern struct StageObjectRecord stage_object_records_11_1[];
extern struct StageObjectRecord stage_object_records_12_0[];
extern struct StageObjectRecord stage_object_records_12_1[];

struct StageObjectRecord* D_800F43C8[DEMO_ALT(13, 12)][2] = {
    { stage_object_records_0_0, stage_object_records_0_1 },
    { stage_object_records_1_0, stage_object_records_1_1 },
    { stage_object_records_2_0, stage_object_records_2_1 },
    { stage_object_records_3_0, stage_object_records_3_1 },
    { stage_object_records_4_0, stage_object_records_4_1 },
    { stage_object_records_5_0, stage_object_records_5_1 },
    { stage_object_records_6_0, stage_object_records_6_1 },
    { stage_object_records_7_0, stage_object_records_7_1 },
    { stage_object_records_8_0, stage_object_records_8_1 },
    { stage_object_records_9_0, NULL },
    { stage_object_records_10_0, NULL },
    { stage_object_records_11_0, stage_object_records_11_1 },
#ifndef VERSION_DEMO
    { stage_object_records_12_0, stage_object_records_12_1 },
#endif
};

#ifdef VERSION_DEMO
struct StageObjectRecord* D_800F4430[12][2] = {
#ifdef VERSION_SATURN_PROTO
    { &stage_object_records_0_0[64], &stage_object_records_0_1[63] },
#else
    { &stage_object_records_0_0[64], &stage_object_records_0_1[64] },
#endif
    { &stage_object_records_1_0[64], &stage_object_records_1_1[90] },
    { &stage_object_records_2_0[68], &stage_object_records_2_1[247] },
    { &stage_object_records_3_0[64], &stage_object_records_3_1[64] },
    { &stage_object_records_4_0[80], &stage_object_records_4_1[64] },
    { &stage_object_records_5_0[103], &stage_object_records_5_1[72] },
    { &stage_object_records_6_0[64], &stage_object_records_6_1[64] },
    { &stage_object_records_7_0[80], &stage_object_records_7_1[64] },
    { &stage_object_records_8_0[77], &stage_object_records_8_1[115] },
    { &stage_object_records_9_0[64], NULL },
    { &stage_object_records_10_0[64], NULL },
    { &stage_object_records_11_0[64], &stage_object_records_11_1[64] },
};
#else
struct StageObjectRecord* D_800F4430[13][2] = {
    { &stage_object_records_0_0[59], &stage_object_records_0_1[49] },
    { &stage_object_records_1_0[51], &stage_object_records_1_1[79] },
    { &stage_object_records_2_0[68], &stage_object_records_2_1[250] },
    { &stage_object_records_3_0[54], &stage_object_records_3_1[65] },
    { &stage_object_records_4_0[43], &stage_object_records_4_1[42] },
    { &stage_object_records_5_0[110], &stage_object_records_5_1[77] },
    { &stage_object_records_6_0[73], &stage_object_records_6_1[41] },
    { &stage_object_records_7_0[80], &stage_object_records_7_1[29] },
    { &stage_object_records_8_0[77], &stage_object_records_8_1[128] },
    { &stage_object_records_9_0[2], NULL },
    { &stage_object_records_10_0[57], NULL },
    { &stage_object_records_11_0[21], &stage_object_records_11_1[50] },
    { &stage_object_records_12_0[26], &stage_object_records_12_1[12] },
};
#endif
