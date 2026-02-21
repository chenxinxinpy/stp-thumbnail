// Minimal C DLL for testing
#include <windows.h>
#include <stdio.h>

static FILE* g_log = NULL;

static void Log(const char* msg)
{
    if (!g_log) {
        fopen_s(&g_log, "C:\\Users\\cxxyt\\project\\stpyulan\\minitest.log", "a");
    }
    if (g_log) {
        fprintf(g_log, "%s\n", msg);
        fflush(g_log);
    }
}

// CLSID
#ifdef __cplusplus
extern "C" {
#endif

const CLSID CLSID_MiniThumbProvider =
{ 0x7ED05302, 0x6A2E, 0x4D9D, { 0xB8, 0xC8, 0x4E, 0x4D, 0x7F, 0x1C, 0x5E, 0x3A } };

#ifdef __cplusplus
}
#endif

class CClassFactory : public IClassFactory
{
public:
    virtual HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void **ppv) {
        char buf[256];
        sprintf(buf, "Factory::QueryInterface %08x-%04x-%04x-%02x%02x-%02x%02x%02x%02x%02x%02x",
            riid.Data1, riid.Data2, riid.Data3,
            riid.Data4[0], riid.Data4[1], riid.Data4[2], riid.Data4[3],
            riid.Data4[4], riid.Data4[5], riid.Data4[6], riid.Data4[7]);
        Log(buf);
        
        if (riid == IID_IUnknown || riid == IID_IClassFactory) {
            *ppv = static_cast<IClassFactory*>(this);
            AddRef();
            return S_OK;
        }
        *ppv = nullptr;
        return E_NOINTERFACE;
    }
    virtual ULONG STDMETHODCALLTYPE AddRef() { return 2; }
    virtual ULONG STDMETHODCALLTYPE Release() { return 1; }
    
    virtual HRESULT STDMETHODCALLTYPE CreateInstance(IUnknown *pUnkOuter, REFIID riid, void **ppv) {
        Log("Factory::CreateInstance");
        *ppv = nullptr;
        if (pUnkOuter) return CLASS_E_NOAGGREGATION;
        
        // Create a minimal COM object
        class CMinObj : public IUnknown {
        public:
            ULONG ref;
            CMinObj() : ref(1) { Log("MinObj created"); }
            virtual HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void **ppv) {
                Log("MinObj::QueryInterface");
                if (riid == IID_IUnknown) {
                    *ppv = this;
                    AddRef();
                    return S_OK;
                }
                *ppv = nullptr;
                return E_NOINTERFACE;
            }
            virtual ULONG STDMETHODCALLTYPE AddRef() { return InterlockedIncrement(&ref); }
            virtual ULONG STDMETHODCALLTYPE Release() { 
                ULONG r = InterlockedDecrement(&ref);
                if (r == 0) delete this;
                return r;
            }
        };
        
        CMinObj* p = new CMinObj();
        HRESULT hr = p->QueryInterface(riid, ppv);
        p->Release();
        return hr;
    }
    
    virtual HRESULT STDMETHODCALLTYPE LockServer(BOOL f) { return S_OK; }
};

static CClassFactory g_ClassFactory;

STDAPI DllGetClassObject(REFCLSID rclsid, REFIID riid, void **ppv) {
    Log("DllGetClassObject called");
    
    char buf[256];
    sprintf(buf, "Looking for CLSID %08x-%04x-%04x-%02x%02x-%02x%02x%02x%02x%02x%02x",
        rclsid.Data1, rclsid.Data2, rclsid.Data3,
        rclsid.Data4[0], rclsid.Data4[1], rclsid.Data4[2], rclsid.Data4[3],
        rclsid.Data4[4], rclsid.Data4[5], rclsid.Data4[6], rclsid.Data4[7]);
    Log(buf);
    
    *ppv = nullptr;
    
    // Check for our CLSID
    const CLSID myclsid = CLSID_MiniThumbProvider;
    if (!IsEqualCLSID(rclsid, myclsid)) {
        Log("Wrong CLSID - returning CLASS_E_CLASSNOTAVAILABLE");
        return CLASS_E_CLASSNOTAVAILABLE;
    }
    
    Log("Returning class factory");
    return g_ClassFactory.QueryInterface(riid, ppv);
}

STDAPI DllCanUnloadNow() { 
    Log("DllCanUnloadNow");
    return S_FALSE;  // Keep loaded
}

STDAPI DllRegisterServer() { Log("DllRegisterServer"); return S_OK; }
STDAPI DllUnregisterServer() { Log("DllUnregisterServer"); return S_OK; }

BOOL WINAPI DllMain(HINSTANCE hinstDLL, DWORD fdwReason, LPVOID lpvReserved) {
    char msg[64];
    sprintf(msg, "DllMain: %d", fdwReason);
    Log(msg);
    return TRUE;
}
