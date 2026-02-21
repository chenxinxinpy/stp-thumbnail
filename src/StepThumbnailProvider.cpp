#include "StepThumbnailProvider.h"
#include <guiddef.h>
#include <shlobj_core.h>
#include <fstream>
#include <vector>

// Simple logging
static void Log(const char* msg)
{
    try {
        std::ofstream log("C:\\Users\\cxxyt\\project\\stpyulan\\test.log", std::ios::app);
        log << msg << std::endl;
        log.close();
    } catch (...) {}
}

// Define the CLSID
EXTERN_C const CLSID CLSID_STPThumbnailProvider =
{ 0x7ed05302, 0x6a2e, 0x4d9d, { 0xb8, 0xc8, 0x4e, 0x4d, 0x7f, 0x1c, 0x5e, 0x3a } };

CSTPThumbnailProvider::CSTPThumbnailProvider()
    : m_cRef(1)
{
    Log("Constructor called");
    m_renderer = std::make_unique<StepRenderer>();
}

CSTPThumbnailProvider::~CSTPThumbnailProvider()
{
    Log("Destructor called");
    if (!m_tempFilePath.empty())
    {
        DeleteFileW(m_tempFilePath.c_str());
    }
}

IFACEMETHODIMP CSTPThumbnailProvider::QueryInterface(REFIID riid, void **ppv)
{
    Log("QueryInterface called");
    if (riid == IID_IUnknown || riid == IID_IInitializeWithStream)
    {
        *ppv = static_cast<IInitializeWithStream*>(this);
        AddRef();
        return S_OK;
    }
    if (riid == IID_IThumbnailProvider)
    {
        *ppv = static_cast<IThumbnailProvider*>(this);
        AddRef();
        return S_OK;
    }
    *ppv = nullptr;
    return E_NOINTERFACE;
}

IFACEMETHODIMP_(ULONG) CSTPThumbnailProvider::AddRef()
{
    return InterlockedIncrement(&m_cRef);
}

IFACEMETHODIMP_(ULONG) CSTPThumbnailProvider::Release()
{
    ULONG cRef = InterlockedDecrement(&m_cRef);
    if (cRef == 0)
    {
        delete this;
    }
    return cRef;
}

IFACEMETHODIMP CSTPThumbnailProvider::Initialize(IStream *pStream, DWORD grfMode)
{
    Log("Initialize called");
    
    if (!m_tempFilePath.empty())
    {
        DeleteFileW(m_tempFilePath.c_str());
        m_tempFilePath.clear();
    }

    if (!SaveStreamToTempFile(pStream, m_tempFilePath))
    {
        Log("Initialize: FAILED to save temp file");
        return E_FAIL;
    }

    Log("Initialize: SUCCESS");
    return S_OK;
}

bool CSTPThumbnailProvider::SaveStreamToTempFile(IStream *pStream, std::wstring& tempPath)
{
    wchar_t tempDir[MAX_PATH];
    if (!GetTempPathW(MAX_PATH, tempDir))
    {
        return false;
    }

    wchar_t tempFile[MAX_PATH];
    if (!GetTempFileNameW(tempDir, L"STP", 0, tempFile))
    {
        return false;
    }

    STATSTG statStg;
    if (FAILED(pStream->Stat(&statStg, STATFLAG_NONAME)))
    {
        return false;
    }

    ULONGLONG fileSize = statStg.cbSize.QuadPart;
    std::vector<BYTE> buffer(static_cast<size_t>(fileSize));
    if (FAILED(pStream->Read(buffer.data(), static_cast<ULONG>(fileSize), nullptr)))
    {
        return false;
    }

    std::ofstream outFile(tempFile, std::ios::binary);
    if (!outFile.is_open())
    {
        return false;
    }
    outFile.write(reinterpret_cast<const char*>(buffer.data()), buffer.size());
    outFile.close();

    tempPath = tempFile;
    return true;
}

IFACEMETHODIMP CSTPThumbnailProvider::GetThumbnail(UINT cx, HBITMAP *phbmp, WTS_ALPHATYPE *pdwAlpha)
{
    Log("GetThumbnail called");
    
    *phbmp = nullptr;
    *pdwAlpha = WTSAT_UNKNOWN;

    if (m_tempFilePath.empty())
    {
        Log("GetThumbnail: temp path empty!");
        return E_FAIL;
    }

    if (!GetThumbnailFromFile(m_tempFilePath.c_str(), cx, phbmp, pdwAlpha))
    {
        Log("GetThumbnail: FAILED");
        return E_FAIL;
    }

    Log("GetThumbnail: SUCCESS");
    return S_OK;
}

bool CSTPThumbnailProvider::GetThumbnailFromFile(const wchar_t* filePath, UINT cx, HBITMAP *phbmp, WTS_ALPHATYPE *pdwAlpha)
{
    Log("GetThumbnailFromFile: loading...");
    
    if (!m_renderer->LoadFile(filePath))
    {
        Log("LoadFile FAILED");
        return false;
    }

    HBITMAP hBitmap = m_renderer->RenderThumbnail(cx, cx);
    if (!hBitmap)
    {
        Log("RenderThumbnail returned NULL");
        return false;
    }

    *phbmp = hBitmap;
    *pdwAlpha = WTSAT_RGB;
    Log("GetThumbnailFromFile: DONE");
    return true;
}

class CClassFactory : public IClassFactory
{
public:
    IFACEMETHODIMP QueryInterface(REFIID riid, void **ppv)
    {
        Log("ClassFactory::QI");
        if (riid == IID_IUnknown || riid == IID_IClassFactory)
        {
            *ppv = static_cast<IClassFactory*>(this);
            AddRef();
            return S_OK;
        }
        *ppv = nullptr;
        return E_NOINTERFACE;
    }
    IFACEMETHODIMP_(ULONG) AddRef() { return 2; }
    IFACEMETHODIMP_(ULONG) Release() { return 1; }
    IFACEMETHODIMP CreateInstance(IUnknown *pUnkOuter, REFIID riid, void **ppv)
    {
        Log("ClassFactory::CreateInstance");
        *ppv = nullptr;
        if (pUnkOuter) return CLASS_E_NOAGGREGATION;
        CSTPThumbnailProvider *p = new (std::nothrow) CSTPThumbnailProvider();
        if (!p) return E_OUTOFMEMORY;
        HRESULT hr = p->QueryInterface(riid, ppv);
        p->Release();
        return hr;
    }
    IFACEMETHODIMP LockServer(BOOL f) { return S_OK; }
};

static long g_cRefModule = 0;
static HINSTANCE g_hInst = nullptr;
static CClassFactory g_ClassFactory;

STDAPI DllCanUnloadNow() { return g_cRefModule == 0 ? S_OK : S_FALSE; }

STDAPI DllGetClassObject(REFCLSID rclsid, REFIID riid, void **ppv)
{
    Log("DllGetClassObject");
    *ppv = nullptr;
    if (!IsEqualCLSID(rclsid, CLSID_STPThumbnailProvider))
        return CLASS_E_CLASSNOTAVAILABLE;
    return g_ClassFactory.QueryInterface(riid, ppv);
}

STDAPI DllRegisterServer() { Log("DllRegisterServer"); return S_OK; }
STDAPI DllUnregisterServer() { Log("DllUnregisterServer"); return S_OK; }
