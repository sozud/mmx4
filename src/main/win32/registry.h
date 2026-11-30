#ifndef REGISTRY_H
#define REGISTRY_H
#include <windows.h>

extern "C" {
extern char win32_config_name[];
}

class Registry {
public:
    Registry()
        : mode(0)
    {
        Registry(win32_config_name, win32_config_name, win32_config_name);
    }
    Registry(char* company, char* product, char* version)
        : mode(0)
    {
        lstrcpyA(this->company, company);
        lstrcpyA(this->product, product);
        lstrcpyA(this->version, version);
    }
    Registry(int root, char* company, char* product, char* version)
        : mode(0)
    {
        Registry(win32_config_name, win32_config_name, win32_config_name);
        Init(root, company, product, version);
    }
    ~Registry() { Open(0); }
    virtual void Init(int root, char* company, char* product, char* version);
    virtual void Close() { Open(0); }
    virtual DWORD GetInt(char* name, DWORD def);
    virtual char* GetString(char* name, char* buf, DWORD size, char* def);
    virtual BOOL GetBinary(char* name, void* buf, DWORD size);
    virtual BOOL SetInt(char* name, DWORD value);
    virtual BOOL SetString(char* name, char* value);
    virtual BOOL SetBinary(char* name, void* data, DWORD size);
    BOOL Open(int mode);

    int mode;
    HKEY root;
    char path[0x400];
    char company[0x100];
    char product[0x100];
    char version[0x100];
    HKEY key;
};

#endif
