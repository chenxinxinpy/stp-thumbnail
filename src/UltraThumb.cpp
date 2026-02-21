// STP Thumbnail Provider - Simple Version with IThumbnailProvider
#include <windows.h>
#include <thumbcache.h>
#include <shlobj_core.h>

static HANDLE g_logFile = NULL;

static void Log(const char* msg)
{
    if (!g_logFile) {
        g_logFile = CreateFileA("C:\\Users\\cxxyt\\project\\stpyulan\\ultratest.log", 
            FILE_APPEND_DATA, FILE_SHARE_READ, NULL, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    }
    if (g_logFile && g_logFile != INVALID_HANDLE_VALUE) {
        DWORD written;
        WriteFile(g_logFile, msg, (DWORD)strlen(msg), &written, NULL);
        WriteFile(g_logFile, "\r\n", 2, &written, NULL);
        FlushFileBuffers(g_logFile);
    }
}

EXTERN_C const CLSID CLSID_STPThumbnailProvider =
{ 0x7ED05302, 0x6A2E, 0x4D9D, { 0xB8, 0xC8, 0x4E, 0x4D, 0x7F, 0x1C, 0x5E, 0x3A } };

// Dynamic OpenCascade loading
static HMODULE g_hOCCT = NULL;
static bool g_OCCTLoaded = false;

static bool LoadOpenCascade()
{
    if (g_OCCTLoaded) return g_hOCCT != NULL;
    
    g_OCCTLoaded = true;
    
    // Try loading TKernel step by step to diagnose
    HMODULE h = NULL;
    
    // Test 1: Load from new OCCT path
    h = LoadLibraryA("C:\\opencascade\\opencascade-7.9.3-vc14-64\\win64\\vc14\\bin\\TKernel.dll");
    if (h) {
        g_hOCCT = h;
        Log("OCCT: Loaded from new OCCT path");
        return true;
    }
    Log("OCCT: Failed to load from new OCCT path");
    
    // Test 2: Load from project bin
    h = LoadLibraryA("C:\\Users\\cxxyt\\project\\stpyulan\\bin\\TKernel.dll");
    if (h) {
        g_hOCCT = h;
        Log("OCCT: Loaded from project bin");
        return true;
    }
    Log("OCCT: Failed to load from project bin");
    
    // Test 3: Load from System32
    h = LoadLibraryA("TKernel.dll");
    if (h) {
        g_hOCCT = h;
        Log("OCCT: Loaded from System32");
        return true;
    }
    Log("OCCT: Failed to load from System32");
    
    DWORD err = GetLastError();
    char buf[64];
    wsprintfA(buf, "OCCT: Final error: %d", err);
    Log(buf);
    
    return false;
}

// Thumbnail Provider implementation
class CSTPThumbnailProvider : public IInitializeWithStream, public IThumbnailProvider
{
public:
    CSTPThumbnailProvider() : m_cRef(1), m_pStream(NULL), m_hasOCCT(false) {
        Log("Constructor");
        m_hasOCCT = LoadOpenCascade();
    }
    virtual ~CSTPThumbnailProvider() {
        Log("Destructor");
        if (m_pStream) m_pStream->Release();
    }

    // IUnknown
    virtual HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void **ppv) {
        Log("ThumbnailProvider::QI");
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
        *ppv = NULL;
        return E_NOINTERFACE;
    }

    virtual ULONG STDMETHODCALLTYPE AddRef() {
        return InterlockedIncrement(&m_cRef);
    }

    virtual ULONG STDMETHODCALLTYPE Release() {
        ULONG cRef = InterlockedDecrement(&m_cRef);
        if (cRef == 0) delete this;
        return cRef;
    }

    // IInitializeWithStream
    virtual HRESULT STDMETHODCALLTYPE Initialize(IStream *pStream, DWORD grfMode) {
        Log("Initialize");
        if (m_pStream) m_pStream->Release();
        m_pStream = pStream;
        m_pStream->AddRef();
        return S_OK;
    }

    // IThumbnailProvider
    virtual HRESULT STDMETHODCALLTYPE GetThumbnail(UINT cx, HBITMAP *phbmp, WTS_ALPHATYPE *pdwAlpha) {
        char buf[128];
        wsprintfA(buf, "GetThumbnail called (OCCT: %s)", m_hasOCCT ? "loaded" : "not loaded");
        Log(buf);
        
        *phbmp = NULL;
        *pdwAlpha = WTSAT_UNKNOWN;

        if (m_hasOCCT) {
            // TODO: Use OpenCascade to render actual 3D preview
            Log("Would render 3D with OpenCascade here...");
        }
        HDC hdc = GetDC(NULL);
        if (!hdc) return E_FAIL;
        
        HDC memDC = CreateCompatibleDC(hdc);
        HBITMAP hBmp = CreateCompatibleBitmap(hdc, cx, cx);
        HBITMAP oldBmp = (HBITMAP)SelectObject(memDC, hBmp);
        
        // Fill with blue color (STEP file indicator)
        HBRUSH hBrush = CreateSolidBrush(RGB(0, 120, 215));
        RECT rc = {0, 0, (LONG)cx, (LONG)cx};
        FillRect(memDC, &rc, hBrush);
        DeleteObject(hBrush);
        
        // Draw "STEP" text
        SetBkMode(memDC, TRANSPARENT);
        SetTextColor(memDC, RGB(255, 255, 255));
        HFONT hFont = CreateFontW(cx/3, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, 
            ANSI_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, 
            DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Arial");
        HFONT oldFont = (HFONT)SelectObject(memDC, hFont);
        DrawTextExW(memDC, L"STEP", -1, &rc, DT_CENTER | DT_VCENTER | DT_SINGLELINE, NULL);
        SelectObject(memDC, oldFont);
        DeleteObject(hFont);
        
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
    IStream* m_pStream;
    bool m_hasOCCT;
};

// Class Factory
class CClassFactory : public IClassFactory
{
public:
    virtual HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void **ppv) {
        Log("Factory::QI");
        if (riid == IID_IUnknown || riid == IID_IClassFactory) {
            *ppv = this;
            AddRef();
            return S_OK;
        }
        *ppv = NULL;
        return E_NOINTERFACE;
    }
    virtual ULONG STDMETHODCALLTYPE AddRef() { return 2; }
    virtual ULONG STDMETHODCALLTYPE Release() { return 1; }
    
    virtual HRESULT STDMETHODCALLTYPE CreateInstance(IUnknown *pUnkOuter, REFIID riid, void **ppv) {
        Log("Factory::CreateInstance");
        *ppv = NULL;
        if (pUnkOuter) return CLASS_E_NOAGGREGATION;
        
        CSTPThumbnailProvider *p = new CSTPThumbnailProvider();
        if (!p) return E_OUTOFMEMORY;
        
        HRESULT hr = p->QueryInterface(riid, ppv);
        p->Release();
        return hr;
    }
    
    virtual HRESULT STDMETHODCALLTYPE LockServer(BOOL f) { return S_OK; }
};

static IClassFactory* g_pFactory = NULL;

STDAPI DllGetClassObject(REFCLSID rclsid, REFIID riid, void **ppv) {
    Log("DllGetClassObject");
    *ppv = NULL;
    
    const CLSID* pTarget = &CLSID_STPThumbnailProvider;
    if (rclsid.Data1 != pTarget->Data1 || rclsid.Data2 != pTarget->Data2 || 
        rclsid.Data3 != pTarget->Data3) {
        Log("Wrong CLSID");
        return CLASS_E_CLASSNOTAVAILABLE;
    }
    
    Log("Returning factory");
    if (!g_pFactory) {
        g_pFactory = new CClassFactory();
    }
    if (g_pFactory) {
        g_pFactory->AddRef();
        *ppv = (IClassFactory*)g_pFactory;
        return S_OK;
    }
    return E_FAIL;
}

STDAPI DllCanUnloadNow() { 
    Log("DllCanUnloadNow");
    return S_FALSE; 
}

STDAPI DllRegisterServer() { Log("DllRegisterServer"); return S_OK; }
STDAPI DllUnregisterServer() { Log("DllUnregisterServer"); return S_OK; }

BOOL WINAPI DllMain(HINSTANCE hinstDLL, DWORD fdwReason, LPVOID lpvReserved) {
    char buf[64];
    wsprintfA(buf, "DllMain: %d", fdwReason);
    Log(buf);
    return TRUE;
}
