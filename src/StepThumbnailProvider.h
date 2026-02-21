#pragma once

#include <windows.h>
#include <shlobj.h>
#include <thumbcache.h>
#include <shlwapi.h>
#include <string>
#include <memory>

#include "StepRenderer.h"

// {7ED05302-6A2E-4B9D-B8C8-4E4D7F1C5E3A}
// CLSID for our thumbnail provider
extern "C" const CLSID CLSID_STPThumbnailProvider;

// C++ COM object for STEP thumbnail provider
class CSTPThumbnailProvider : public IInitializeWithStream, public IThumbnailProvider
{
public:
    CSTPThumbnailProvider();
    virtual ~CSTPThumbnailProvider();

    // IUnknown
    IFACEMETHODIMP QueryInterface(REFIID riid, void **ppv);
    IFACEMETHODIMP_(ULONG) AddRef();
    IFACEMETHODIMP_(ULONG) Release();

    // IInitializeWithStream
    IFACEMETHODIMP Initialize(IStream *pStream, DWORD grfMode);

    // IThumbnailProvider
    IFACEMETHODIMP GetThumbnail(UINT cx, HBITMAP *phbmp, WTS_ALPHATYPE *pdwAlpha);

private:
    bool SaveStreamToTempFile(IStream *pStream, std::wstring& tempPath);
    bool GetThumbnailFromFile(const wchar_t* filePath, UINT cx, HBITMAP *phbmp, WTS_ALPHATYPE *pdwAlpha);

    long m_cRef;
    std::wstring m_tempFilePath;
    std::unique_ptr<StepRenderer> m_renderer;
};
