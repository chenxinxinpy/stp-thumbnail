// Simple test thumbnail provider - no dependencies
#include <windows.h>
#include <thumbcache.h>
#include <shlobj_core.h>
#include <fstream>

static std::ofstream* g_pLog = nullptr;

static void Log(const char* msg)
{
    if (g_pLog && g_pLog->is_open()) {
        *g_pLog << msg << std::endl;
        g_pLog->flush();
    }
}

// CLSID
EXTERN_C const CLSID CLSID_SimpleThumbProvider =
{ 0x7ED05302, 0x6A2E, 0x4D9D, { 0xB8, 0xC8, 0x4E, 0x4D, 0x7F, 0x1C, 0x5E, 0x3A } };

class CSimpleThumbProvider : public IInitializeWithStream, public IThumbnailProvider
{
public:
    CSimpleThumbProvider() : m_cRef(1) {
        Log("Constructor");
    }
    virtual ~CSimpleThumbProvider() {
        Log("Destructor");
    }

    IFACEMETHODIMP QueryInterface(REFIID riid, void **ppv) {
        Log("QueryInterface");
        if (riid == IID_IUnknown || riid == IID_IInitializeWithStream) {
            *ppv = static_cast<IInitializeWithStream*>(this);
            AddRef();
            return S_OK;
        }
        if (riid == IID_IThumbnailProvider) {
            *ppv = static_cast<IThumbnailProvider*>(this);
            AddRef();
            return S_OK;
        }
        *ppv = nullptr;
        return E_NOINTERFACE;
    }

    IFACEMETHODIMP_(ULONG) AddRef() {
        return InterlockedIncrement(&m_cRef);
    }

    IFACEMETHODIMP_(ULONG) Release() {
        ULONG cRef = InterlockedDecrement(&m_cRef);
        if (cRef == 0) delete this;
        return cRef;
    }

    IFACEMETHODIMP Initialize(IStream *pStream, DWORD grfMode) {
        Log("Initialize");
        return S_OK;
    }

    IFACEMETHODIMP GetThumbnail(UINT cx, HBITMAP *phbmp, WTS_ALPHATYPE *pdwAlpha) {
        Log("GetThumbnail called");
        
        // Create a simple colored bitmap
        HDC hdc = GetDC(NULL);
        if (!hdc) return E_FAIL;
        
        HDC memDC = CreateCompatibleDC(hdc);
        HBITMAP hBmp = CreateCompatibleBitmap(hdc, cx, cx);
        HBITMAP oldBmp = (HBITMAP)SelectObject(memDC, hBmp);
        
        // Fill with blue color
        HBRUSH hBrush = CreateSolidBrush(RGB(0, 120, 215));
        RECT rc = {0, 0, (LONG)cx, (LONG)cx};
        FillRect(memDC, &rc, hBrush);
        DeleteObject(hBrush);
        
        SelectObject(memDC, oldBmp);
        DeleteDC(memDC);
        ReleaseDC(NULL, hdc);
        
        *phbmp = hBmp;
        *pdwAlpha = WTSAT_RGB;
        
        Log("GetThumbnail returning bitmap");
        return S_OK;
    }

private:
    long m_cRef;
};

class CClassFactory : public IClassFactory
{
public:
    IFACEMETHODIMP QueryInterface(REFIID riid, void **ppv) {
        Log("Factory::QueryInterface");
        if (riid == IID_IUnknown || riid == IID_IClassFactory) {
            *ppv = static_cast<IClassFactory*>(this);
            AddRef();
            return S_OK;
        }
        *ppv = nullptr;
        return E_NOINTERFACE;
    }
    IFACEMETHODIMP_(ULONG) AddRef() { return 2; }
    IFACEMETHODIMP_(ULONG) Release() { return 1; }
    
    IFACEMETHODIMP CreateInstance(IUnknown *pUnkOuter, REFIID riid, void **ppv) {
        Log("Factory::CreateInstance");
        *ppv = nullptr;
        if (pUnkOuter) return CLASS_E_NOAGGREGATION;
        CSimpleThumbProvider *p = new (std::nothrow) CSimpleThumbProvider();
        if (!p) return E_OUTOFMEMORY;
        HRESULT hr = p->QueryInterface(riid, ppv);
        p->Release();
        return hr;
    }
    
    IFACEMETHODIMP LockServer(BOOL f) { return S_OK; }
};

static long g_cRefModule = 0;
static CClassFactory g_ClassFactory;

static void InitLog() {
    g_pLog = new std::ofstream("C:\\Users\\cxxyt\\project\\stpyulan\\simple_test.log", std::ios::app);
    Log("Log initialized");
}

STDAPI DllCanUnloadNow() { 
    Log("DllCanUnloadNow");
    return S_FALSE;  // Keep loaded for COM
}

STDAPI DllGetClassObject(REFCLSID rclsid, REFIID riid, void **ppv) {
    Log("DllGetClassObject");
    *ppv = nullptr;
    if (!IsEqualCLSID(rclsid, CLSID_SimpleThumbProvider))
        return CLASS_E_CLASSNOTAVAILABLE;
    return g_ClassFactory.QueryInterface(riid, ppv);
}

STDAPI DllRegisterServer() { 
    Log("DllRegisterServer");
    return S_OK; 
}

STDAPI DllUnregisterServer() { 
    Log("DllUnregisterServer");
    return S_OK; 
}

BOOL WINAPI DllMain(HINSTANCE hinstDLL, DWORD fdwReason, LPVOID lpvReserved) {
    char msg[256];
    sprintf(msg, "DllMain: %d", fdwReason);
    
    if (fdwReason == DLL_PROCESS_ATTACH) {
        // Initialize logging FIRST
        g_pLog = new std::ofstream("C:\\Users\\cxxyt\\project\\stpyulan\\simple_test.log", std::ios::app);
        Log(msg);
        
        // DON'T call CoInitializeEx here - let COM do it
        // Disable thread attachment notifications for performance
        DisableThreadLibraryCalls(hinstDLL);
        Log("DllMain: attach complete");
    }
    else if (fdwReason == DLL_PROCESS_DETACH) {
        Log(msg);
        if (g_pLog) {
            delete g_pLog;
            g_pLog = nullptr;
        }
    }
    else {
        Log(msg);
    }
    
    return TRUE;
}
