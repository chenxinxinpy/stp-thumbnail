#include <windows.h>
#include <shlobj.h>
#include <thumbcache.h>
#include <shlwapi.h>
#include <fstream>

#pragma comment(lib, "kernel32.lib")
#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "ole32.lib")
#pragma comment(lib, "oleaut32.lib")
#pragma comment(lib, "shlwapi.lib")
#pragma comment(lib, "uuid.lib")

static void Log(LPCSTR msg) {
    FILE* f = fopen("C:\\Users\\cxxyt\\project\\stpyulan\\dll_call.log", "a");
    if (f) { fprintf(f, "%s\n", msg); fclose(f); }
}

void LogInt(LPCSTR name, int val) {
    FILE* f = fopen("C:\\Users\\cxxyt\\project\\stpyulan\\dll_call.log", "a");
    if (f) { fprintf(f, "%s = %d\n", name, val); fclose(f); }
}

// {7ED05302-6A2E-4D9D-B8C8-4E4D7F1C5E3A}
EXTERN_C const CLSID CLSID_STPThumbnailProvider = 
{ 0x7ed05302, 0x6a2e, 0x4d9d, { 0xb8, 0xc8, 0x4e, 0x4d, 0x7f, 0x1c, 0x5e, 0x3a } };

class CThumbProvider : public IInitializeWithStream, public IThumbnailProvider {
public:
    LONG m_cRef;
    wchar_t m_path[MAX_PATH];
    
    CThumbProvider() : m_cRef(1) {
        m_path[0] = 0;
        Log("CThumbProvider created");
    }
    virtual ~CThumbProvider() {
        Log("CThumbProvider destroyed");
    }
    
    // IUnknown
    IFACEMETHODIMP QueryInterface(REFIID riid, void** ppv) {
        Log("QueryInterface");
        if (riid == IID_IUnknown || riid == IID_IInitializeWithStream) {
            *ppv = (IInitializeWithStream*)this; AddRef(); return S_OK;
        }
        if (riid == IID_IThumbnailProvider) {
            *ppv = (IThumbnailProvider*)this; AddRef(); return S_OK;
        }
        *ppv = nullptr;
        return E_NOINTERFACE;
    }
    IFACEMETHODIMP_(ULONG) AddRef() { return InterlockedIncrement(&m_cRef); }
    IFACEMETHODIMP_(ULONG) Release() { 
        ULONG r = InterlockedDecrement(&m_cRef);
        if (r == 0) delete this;
        return r;
    }
    
    // IInitializeWithStream
    IFACEMETHODIMP Initialize(IStream* pStream, DWORD grfMode) {
        Log("Initialize called");
        
        // Get temp file
        wchar_t tempDir[MAX_PATH], tempFile[MAX_PATH];
        GetTempPathW(MAX_PATH, tempDir);
        GetTempFileNameW(tempDir, L"STP", 0, tempFile);
        
        // Copy stream to file
        STATSTG st;
        pStream->Stat(&st, STATFLAG_NONAME);
        BYTE* buf = new BYTE[(size_t)st.cbSize.QuadPart];
        pStream->Read(buf, (ULONG)st.cbSize.QuadPart, nullptr);
        
        FILE* f = _wfopen(tempFile, L"wb");
        if (f) { fwrite(buf, 1, (size_t)st.cbSize.QuadPart, f); fclose(f); }
        delete[] buf;
        
        wcscpy_s(m_path, tempFile);
        Log("Initialize done");
        return S_OK;
    }
    
    // IThumbnailProvider  
    IFACEMETHODIMP GetThumbnail(UINT cx, HBITMAP* phbmp, WTS_ALPHATYPE* pdwAlpha) {
        Log("GetThumbnail called");
        LogInt("cx =", cx);
        
        *phbmp = nullptr;
        *pdwAlpha = WTSAT_UNKNOWN;
        
        if (m_path[0] == 0) {
            Log("No path!");
            return E_FAIL;
        }
        
        // Create simple bitmap
        HDC hdc = CreateCompatibleDC(nullptr);
        BITMAPINFO bi = {};
        bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bi.bmiHeader.biWidth = cx;
        bi.bmiHeader.biHeight = -cx;
        bi.bmiHeader.biPlanes = 1;
        bi.bmiHeader.biBitCount = 32;
        bi.bmiHeader.biCompression = BI_RGB;
        
        void* bits = nullptr;
        HBITMAP hb = CreateDIBSection(hdc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
        
        if (hb) {
            // Fill with blue color
            int* p = (int*)bits;
            for (int i = 0; i < cx*cx; i++) p[i] = 0xFFFF0000; // Blue
            
            HBRUSH br = CreateSolidBrush(RGB(0, 0, 255));
            SelectObject(hdc, br);
            Rectangle(hdc, 0, 0, cx, cx);
            DeleteObject(br);
            
            *phbmp = hb;
            *pdwAlpha = WTSAT_RGB;
            Log("Returning blue square!");
        } else {
            Log("Failed to create bitmap");
        }
        
        DeleteDC(hdc);
        return S_OK;
    }
};

class CFactory : public IClassFactory {
public:
    IFACEMETHODIMP QueryInterface(REFIID riid, void** ppv) {
        if (riid == IID_IUnknown || riid == IID_IClassFactory) {
            *ppv = (IClassFactory*)this; return S_OK;
        }
        *ppv = nullptr;
        return E_NOINTERFACE;
    }
    IFACEMETHODIMP_(ULONG) AddRef() { return 2; }
    IFACEMETHODIMP_(ULONG) Release() { return 1; }
    IFACEMETHODIMP CreateInstance(IUnknown* p, REFIID riid, void** ppv) {
        Log("Factory::CreateInstance");
        *ppv = nullptr;
        if (p) return CLASS_E_NOAGGREGATION;
        CThumbProvider* pth = new CThumbProvider();
        HRESULT hr = pth->QueryInterface(riid, ppv);
        pth->Release();
        return hr;
    }
    IFACEMETHODIMP LockServer(BOOL f) { return S_OK; }
};

static CFactory g_factory;

STDAPI DllGetClassObject(REFCLSID r, REFIID i, void** p) {
    Log("DllGetClassObject");
    if (!IsEqualCLSID(r, CLSID_STPThumbnailProvider)) return CLASS_E_CLASSNOTAVAILABLE;
    return g_factory.QueryInterface(i, p);
}

STDAPI DllCanUnloadNow() { return S_OK; }
STDAPI DllRegisterServer() { Log("DllRegisterServer"); return S_OK; }
STDAPI DllUnregisterServer() { Log("DllUnregisterServer"); return S_OK; }

BOOL WINAPI DllMain(HINSTANCE h, DWORD r, LPVOID) {
    if (r == DLL_PROCESS_ATTACH) {
        Log("DllMain ATTACH");
    }
    return TRUE;
}
