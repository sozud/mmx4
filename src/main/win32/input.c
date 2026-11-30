#include "common.h"

#ifdef MMX4_WIN32
struct Win32InputGuid {
    u32 data1;
    u16 data2;
    u16 data3;
    u8 data4[8];
};

struct Win32InputDeviceInstance {
    u32 size;
    struct Win32InputGuid instance;
    struct Win32InputGuid product;
    u32 device_type;
    char instance_name[260];
    char product_name[260];
    struct Win32InputGuid force_feedback_driver;
    u16 usage_page;
    u16 usage;
};

struct Win32InputDeviceCaps {
    u32 size;
    u32 flags;
    u32 device_type;
    u32 axes;
    u32 buttons;
    u32 povs;
    u32 force_feedback_sample_period;
    u32 force_feedback_min_time_resolution;
    u32 firmware_revision;
    u32 hardware_revision;
    u32 force_feedback_driver_version;
};

struct IDirectInputDevice2A;

struct Win32InputDevice {
    s32 active;
    struct IDirectInputDevice2A* device;
    struct Win32InputDeviceInstance instance;
    struct Win32InputDeviceCaps capabilities;
};

void* win32_input_window = 0;
struct Win32InputDevice win32_input_devices[10] = { 0 };
s32 win32_input_device_count = 0;
#endif
