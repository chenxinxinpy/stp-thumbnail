// Simple test to verify thumbnail provider works
#include <windows.h>
#include <shlobj.h>
#include <thumbcache.h>
#include <shlwapi.h>
#include <stdio.h>
#include <stdlib.h>

// CLSID
static const CLSID CLSID_STPThumb = 
{ 0x7ed05302, 0x6a2e, 0x4d9d, { 0xb8, 0xc8, 0x4e, 0x4d, 0x7f, 0x1c, 0x5e, 0x3a } };

void main() {
    printf("Testing CLSID...\n");
    
    IClassFactory* pFactory = NULL;
    HRESULT hr = CoGetClassObject(&CLSID_STPThumb, CLSCTX_INPROC_SERVER, NULL, &IID_IClassFactory, (void**)&pFactory);
    
    if (FAILED(hr)) {
        printf("CoGetClassObject failed: 0x%08X\n", hr);
        return;
    }
    
    printf("Got class factory!\n");
    
    IThumbnailProvider* pThumb = NULL;
    hr = pFactory->CreateInstance(NULL, &IID_IThumbnailProvider, (void**)&pThumb);
    
    if (FAILED(hr)) {
        printf("CreateInstance failed: 0x%08X\n", hr);
        pFactory->Release();
        return;
    }
    
    printf("Got thumbnail provider!\n");
    
    // Load file
    IStream* pStream = NULL;
    hr = SHCreateStreamOnFileW(L"C:\\Users\\cxxyt\\project\\stpyulan\\底座.stp", STGM_READ, &pStream);
    
    if (FAILED(hr)) {
        printf("SHCreateStreamOnFileW failed: 0x%08X\n", hr);
        pThumb->Release();
        pFactory->Release();
        return;
    }
    
    printf("File stream created!\n");
    
    IInitializeWithStream* pInit = NULL;
    hr = pThumb->QueryInterface(&IID_IInitializeWithStream, (void**)&pInit);
    
    if (SUCCEEDED(hr)) {
        printf("Calling Initialize...\n");
        hr = pInit->Initialize(pStream, STGM_READ);
        pInit->Release();
        
        if (SUCCEEDED(hr)) {
            printf("Initialize succeeded!\n");
            
            HBITMAP hbmp = NULL;
            int alpha = 0;
            
            printf("Calling GetThumbnail...\n");
            hr = pThumb->GetThumbnail(256, &hbmp, &alpha);
            
            if (SUCCEEDED(hr) && hbmp) {
                printf("GetThumbnail succeeded! HBITMAP = %p\n", hbmp);
                DeleteObject(hbmp);
            } else {
                printf("GetThumbnail failed: 0x%08X\n", hr);
            }
        }
    }
    
    pStream->Release();
    pThumb->Release();
    pFactory->Release();
    
    printf("Test complete.\n");
}
