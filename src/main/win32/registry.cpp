#include <windows.h>
#include "registry.h"


void Registry::Init(int root, char* company, char* product, char* version)
{
    Close();
    if (root != 0) {
        switch (root) {
        case 1:
            this->root = HKEY_CURRENT_USER;
            lstrcpyA(path, "Software");
            break;
        case 2:
            this->root = HKEY_LOCAL_MACHINE;
            lstrcpyA(path, "SOFTWARE");
            break;
        }
    }
    if (company != 0) {
        lstrcpyA(this->company, company);
    }
    if (lstrlenA(this->company) > 0) {
        lstrcatA(path, "\\");
        lstrcatA(path, this->company);
    }
    if (product != 0) {
        lstrcpyA(this->product, product);
    }
    if (lstrlenA(this->product) > 0) {
        lstrcatA(path, "\\");
        lstrcatA(path, this->product);
    }
    if (version != 0) {
        lstrcpyA(this->version, version);
    }
    if (lstrlenA(this->version) > 0) {
        lstrcatA(path, "\\");
        lstrcatA(path, this->version);
    }
}

BOOL Registry::Open(int mode)
{
    DWORD disposition;

    if (this->mode == mode) {
        return TRUE;
    }
    switch (this->mode) {
    case 0:
        break;
    case 1:
        RegCloseKey(key);
        key = 0;
        break;
    case 2:
        RegFlushKey(key);
        RegCloseKey(key);
        key = 0;
        break;
    }
    this->mode = 0;
    switch (mode) {
    case 0:
        break;
    case 1:
        key = 0;
        if (RegOpenKeyExA(root, path, 0, KEY_ALL_ACCESS, &key) != 0) {
            return FALSE;
        }
        break;
    case 2:
        key = 0;
        if (RegOpenKeyExA(root, path, 0, KEY_ALL_ACCESS, &key) != 0) {
            if (RegCreateKeyExA(root, path, 0, 0, REG_OPTION_VOLATILE, KEY_ALL_ACCESS, 0, &key, &disposition) != 0) {
                return FALSE;
            }
        }
        break;
    }
    this->mode = mode;
    return TRUE;
}

DWORD Registry::GetInt(char* name, DWORD def)
{
    DWORD size;
    DWORD type;
    DWORD ret;

    Open(1);
    type = REG_DWORD;
    size = 4;
    if (RegQueryValueExA(key, name, 0, &type, (BYTE*)&ret, &size) != 0) {
        ret = def;
    }
    return ret;
}

char* Registry::GetString(char* name, char* buf, DWORD size, char* def)
{
    DWORD cb;
    DWORD type;
    LONG ret;

    Open(1);
    type = REG_SZ;
    cb = size;
    ret = RegQueryValueExA(key, name, 0, &type, (BYTE*)buf, &cb);
    if (ret != 0 && def != 0) {
        size = lstrlenA(def + 1);
        lstrcpyA(buf, def);
    }
    size = cb;
    return buf;
}

BOOL Registry::GetBinary(char* name, void* buf, DWORD size)
{
    LONG result;
    DWORD cb;
    DWORD type;

    Open(1);
    type = REG_BINARY;
    cb = size;
    result = RegQueryValueExA(key, name, 0, &type, (BYTE*)buf, &cb);
    if (result != 0) {
        if (result == ERROR_MORE_DATA) {
            return FALSE;
        }
        return FALSE;
    }
    size = cb;
    return TRUE;
}

BOOL Registry::SetInt(char* name, DWORD value)
{
    Open(2);
    return RegSetValueExA(key, name, 0, REG_DWORD, (BYTE*)&value, 4) == 0;
}

BOOL Registry::SetString(char* name, char* value)
{
    Open(2);
    return RegSetValueExA(key, name, 0, REG_SZ, (BYTE*)value, lstrlenA(value) + 1) == 0;
}

BOOL Registry::SetBinary(char* name, void* data, DWORD size)
{
    Open(2);
    return RegSetValueExA(key, name, 0, REG_BINARY, (BYTE*)data, size) == 0;
}
