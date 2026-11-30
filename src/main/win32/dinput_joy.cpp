#include <windows.h>
#include <string.h>

struct DIDEVICEINSTANCEA {
    DWORD dwSize;
    GUID guidInstance;
    GUID guidProduct;
    DWORD dwDevType;
    CHAR tszInstanceName[MAX_PATH];
    CHAR tszProductName[MAX_PATH];
    GUID guidFFDriver;
    WORD wUsagePage;
    WORD wUsage;
};

struct DIDEVCAPS {
    DWORD dwSize;
    DWORD dwFlags;
    DWORD dwDevType;
    DWORD dwAxes;
    DWORD dwButtons;
    DWORD dwPOVs;
    DWORD dwFFSamplePeriod;
    DWORD dwFFMinTimeResolution;
    DWORD dwFirmwareRevision;
    DWORD dwHardwareRevision;
    DWORD dwFFDriverVersion;
};

struct DIPROPHEADER {
    DWORD dwSize;
    DWORD dwHeaderSize;
    DWORD dwObj;
    DWORD dwHow;
};

struct DIPROPDWORD {
    DIPROPHEADER diph;
    DWORD dwData;
};

struct DIPROPRANGE {
    DIPROPHEADER diph;
    LONG lMin;
    LONG lMax;
};

struct DIDATAFORMAT;

class IDirectInputDeviceA {
public:
    virtual HRESULT __stdcall QueryInterface(const GUID& riid, void** ppv) = 0;
    virtual ULONG __stdcall AddRef() = 0;
    virtual ULONG __stdcall Release() = 0;
    virtual HRESULT __stdcall GetCapabilities(DIDEVCAPS* caps) = 0;
    virtual HRESULT __stdcall EnumObjects(void* cb, void* ref, DWORD flags) = 0;
    virtual HRESULT __stdcall GetProperty(const GUID& prop, DIPROPHEADER* ph) = 0;
    virtual HRESULT __stdcall SetProperty(const GUID& prop, const DIPROPHEADER* ph) = 0;
    virtual HRESULT __stdcall Acquire() = 0;
    virtual HRESULT __stdcall Unacquire() = 0;
    virtual HRESULT __stdcall GetDeviceState(DWORD size, void* data) = 0;
    virtual HRESULT __stdcall GetDeviceData(DWORD size, void* data, DWORD* count, DWORD flags) = 0;
    virtual HRESULT __stdcall SetDataFormat(const DIDATAFORMAT* format) = 0;
    virtual HRESULT __stdcall SetEventNotification(HANDLE event) = 0;
    virtual HRESULT __stdcall SetCooperativeLevel(HWND hwnd, DWORD flags) = 0;
    virtual HRESULT __stdcall GetObjectInfo(void* info, DWORD obj, DWORD how) = 0;
    virtual HRESULT __stdcall GetDeviceInfo(DIDEVICEINSTANCEA* info) = 0;
    virtual HRESULT __stdcall RunControlPanel(HWND owner, DWORD flags) = 0;
    virtual HRESULT __stdcall Initialize(HINSTANCE inst, DWORD version, const GUID& guid) = 0;
};

class IDirectInputDevice2A : public IDirectInputDeviceA {
public:
    virtual HRESULT __stdcall CreateEffect(const GUID& guid, void* effect, void** out, void* outer) = 0;
    virtual HRESULT __stdcall EnumEffects(void* cb, void* ref, DWORD type) = 0;
    virtual HRESULT __stdcall GetEffectInfo(void* info, const GUID& guid) = 0;
    virtual HRESULT __stdcall GetForceFeedbackState(DWORD* state) = 0;
    virtual HRESULT __stdcall SendForceFeedbackCommand(DWORD flags) = 0;
    virtual HRESULT __stdcall EnumCreatedEffectObjects(void* cb, void* ref, DWORD flags) = 0;
    virtual HRESULT __stdcall Escape(void* escape) = 0;
    virtual HRESULT __stdcall Poll() = 0;
};

typedef BOOL(__stdcall* LPDIENUMDEVICESCALLBACKA)(const DIDEVICEINSTANCEA* inst, void* ref);

class IDirectInputA {
public:
    virtual HRESULT __stdcall QueryInterface(const GUID& riid, void** ppv) = 0;
    virtual ULONG __stdcall AddRef() = 0;
    virtual ULONG __stdcall Release() = 0;
    virtual HRESULT __stdcall CreateDevice(const GUID& guid, IDirectInputDeviceA** dev, IUnknown* outer) = 0;
    virtual HRESULT __stdcall EnumDevices(DWORD type, LPDIENUMDEVICESCALLBACKA cb, void* ref, DWORD flags) = 0;
    virtual HRESULT __stdcall GetDeviceStatus(const GUID& guid) = 0;
    virtual HRESULT __stdcall RunControlPanel(HWND owner, DWORD flags) = 0;
    virtual HRESULT __stdcall Initialize(HINSTANCE inst, DWORD version) = 0;
};

struct InputDevice {
    int active;
    IDirectInputDevice2A* device;
    DIDEVICEINSTANCEA instance;
    DIDEVCAPS caps;
};

#define DIERR_INPUTLOST ((HRESULT)0x8007001E)
#define DIERR_NOTACQUIRED ((HRESULT)0x8007000C)
#define DIPROP_BUFFERSIZE (*(const GUID*)1)
#define DIPROP_RANGE (*(const GUID*)4)
#define DIPROP_DEADZONE (*(const GUID*)5)

extern "C" {
extern HWND win32_input_window;
extern InputDevice win32_input_devices[10];
extern int win32_input_device_count;
extern const GUID IID_IDirectInputDevice2A;
extern const GUID GUID_SysKeyboard;
extern const DIDATAFORMAT c_dfDIKeyboard;
extern const DIDATAFORMAT c_dfDIJoystick;

HRESULT __stdcall DirectInputCreateA(HINSTANCE inst, DWORD version, IDirectInputA** out, IUnknown* outer);

void joy_add_device(IDirectInputDeviceA* dev, DIDEVICEINSTANCEA* inst);
HRESULT joy_set_property(IDirectInputDeviceA* dev, const GUID& prop, DWORD obj, DWORD how, DWORD data);
int joy_init_keyboard(IDirectInputA* di);
BOOL __stdcall joy_enum_device(const DIDEVICEINSTANCEA* inst, void* ref);
int joy_init(HINSTANCE inst, HWND hwnd);
void joy_shutdown(void);
int joy_read_keyboard(BYTE* state);
int joy_read(int index, void* state);
int joy_acquire_all(void);
int joy_acquire(int index);
int joy_count(void);
}

void joy_add_device(IDirectInputDeviceA* dev, DIDEVICEINSTANCEA* inst)
{
    HRESULT hr;

    if (win32_input_device_count < 10) {
        hr = dev->QueryInterface(IID_IDirectInputDevice2A, (void**)&win32_input_devices[win32_input_device_count].device);
        win32_input_devices[win32_input_device_count].instance = *inst;
        win32_input_devices[win32_input_device_count].active = 1;
        win32_input_devices[win32_input_device_count].caps.dwSize = sizeof(DIDEVCAPS);
        dev->GetCapabilities(&win32_input_devices[win32_input_device_count].caps);
        if (hr >= 0) {
            win32_input_device_count++;
        }
    }
}

HRESULT joy_set_property(IDirectInputDeviceA* dev, const GUID& prop, DWORD obj, DWORD how, DWORD data)
{
    DIPROPDWORD dipdw;

    dipdw.diph.dwSize = sizeof(DIPROPDWORD);
    dipdw.diph.dwHeaderSize = sizeof(DIPROPHEADER);
    dipdw.diph.dwObj = obj;
    dipdw.diph.dwHow = how;
    dipdw.dwData = data;
    return dev->SetProperty(prop, &dipdw.diph);
}

int joy_init_keyboard(IDirectInputA* di)
{
    IDirectInputDeviceA* dev;
    DIDEVICEINSTANCEA inst;

    if (di->CreateDevice(GUID_SysKeyboard, &dev, 0) != 0) {
        return 0;
    }
    if (dev->SetDataFormat(&c_dfDIKeyboard) != 0) {
        goto fail;
    }
    if (dev->SetCooperativeLevel(win32_input_window, 6) != 0) {
        goto fail;
    }
    if (joy_set_property(dev, DIPROP_BUFFERSIZE, 0, 0, 256) != 0) {
        goto fail;
    }
    inst.dwSize = sizeof(DIDEVICEINSTANCEA);
    if (dev->GetDeviceInfo(&inst) != 0) {
        goto fail;
    }
    joy_add_device(dev, &inst);
    dev->Release();
    return 1;

fail:
    dev->Release();
    return 0;
}

BOOL __stdcall joy_enum_device(const DIDEVICEINSTANCEA* inst, void* ref)
{
    IDirectInputA* di;
    IDirectInputDeviceA* dev;
    DIPROPRANGE diprg;

    di = (IDirectInputA*)ref;
    if (di->CreateDevice(inst->guidInstance, &dev, 0) != 0) {
        return TRUE;
    }
    if (dev->SetDataFormat(&c_dfDIJoystick) != 0) {
        goto next;
    }
    if (dev->SetCooperativeLevel(win32_input_window, 6) != 0) {
        goto next;
    }
    diprg.diph.dwSize = sizeof(DIPROPRANGE);
    diprg.diph.dwHeaderSize = sizeof(DIPROPHEADER);
    diprg.diph.dwObj = 0;
    diprg.diph.dwHow = 1;
    diprg.lMin = -1024;
    diprg.lMax = 1024;
    if (dev->SetProperty(DIPROP_RANGE, &diprg.diph) != 0) {
        goto fail;
    }
    diprg.diph.dwObj = 4;
    if (dev->SetProperty(DIPROP_RANGE, &diprg.diph) != 0) {
        goto fail;
    }
    diprg.diph.dwObj = 8;
    dev->SetProperty(DIPROP_RANGE, &diprg.diph);
    diprg.diph.dwObj = 0x18;
    dev->SetProperty(DIPROP_RANGE, &diprg.diph);
    if (joy_set_property(dev, DIPROP_DEADZONE, 0, 1, 5000) != 0) {
        goto fail;
    }
    if (joy_set_property(dev, DIPROP_DEADZONE, 4, 1, 5000) != 0) {
        goto fail;
    }
    joy_add_device(dev, (DIDEVICEINSTANCEA*)inst);

next:
    dev->Release();
    return TRUE;

fail:
    dev->Release();
    return FALSE;
}

int joy_init(HINSTANCE inst, HWND hwnd)
{
    IDirectInputA* di;
    int ok;

    win32_input_window = hwnd;
    memset(win32_input_devices, 0, sizeof(win32_input_devices));
    if (DirectInputCreateA(inst, 0x300, &di, 0) != 0) {
        return 0;
    }
    ok = joy_init_keyboard(di);
    di->Release();
    if (ok == 0) {
        return 0;
    }
    if (DirectInputCreateA(inst, 0x500, &di, 0) == 0) {
        di->EnumDevices(4, joy_enum_device, di, 1);
        di->Release();
    }
    return 1;
}

void joy_shutdown(void)
{
    int i;

    for (i = 0; i < win32_input_device_count; i++) {
        if (win32_input_devices[i].device != 0) {
            win32_input_devices[i].device->Unacquire();
            win32_input_devices[i].device->Release();
            win32_input_devices[i].device = 0;
        }
    }
    win32_input_device_count = 0;
}

int joy_read_keyboard(BYTE* state)
{
    HRESULT hr;

    if (win32_input_devices[0].device != 0 && win32_input_devices[0].active != 0) {
        hr = win32_input_devices[0].device->GetDeviceState(256, state);
        if (hr != 0) {
            if (hr == DIERR_INPUTLOST || hr == DIERR_NOTACQUIRED) {
                joy_acquire(0);
            }
            return 0;
        }
    }
    return 1;
}

int joy_read(int index, void* state)
{
    HRESULT hr;

    if (win32_input_devices[index].device != 0) {
        hr = win32_input_devices[index].device->Poll();
        hr = win32_input_devices[index].device->GetDeviceState(0x50, state);
        if (hr != 0) {
            if (hr == DIERR_INPUTLOST || hr == DIERR_NOTACQUIRED) {
                joy_acquire(index);
            }
            return 0;
        }
        return 1;
    }
    return 0;
}

int joy_acquire_all(void)
{
    int i3;
    int ok;

    ok = 1;
    for (i3 = 0; i3 < 10; i3++) {
        if (!joy_acquire(0)) {
            ok = 0;
        }
    }
    return ok;
}

int joy_acquire(int index)
{
    HRESULT hr;

    if (win32_input_devices[index].device != 0) {
        hr = win32_input_devices[index].device->Acquire();
        if (hr >= 0) {
            return 1;
        }
        return 0;
    }
    return 0;
}

int joy_count(void)
{
    return win32_input_device_count;
}
