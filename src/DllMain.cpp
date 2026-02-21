#include <windows.h>
#include <shlobj.h>
#include <thumbcache.h>
#include <shlwapi.h>
#include <fstream>

// Simple logging
static std::ofstream* g_pLog = nullptr;

static void Log(const char* msg)
{
    if (!g_pLog) {
        g_pLog = new std::ofstream("C:\\Users\\cxxyt\\project\\stpyulan\\test.log", std::ios::app);
    }
    if (g_pLog && g_pLog->is_open()) {
        *g_pLog << msg << std::endl;
        g_pLog->flush();
    }
}

// Ensure we link with the correct libraries
#pragma comment(lib, "kernel32.lib")
#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "ole32.lib")
#pragma comment(lib, "oleaut32.lib")
#pragma comment(lib, "shlwapi.lib")
#pragma comment(lib, "uuid.lib")

// Global reference count
static long g_cRefModule = 0;
static HINSTANCE g_hInst = NULL;

BOOL APIENTRY DllMain(HINSTANCE hInstance, DWORD dwReason, LPVOID lpReserved)
{
    char buf[64];
    sprintf(buf, "DllMain: %d", dwReason);
    Log(buf);
    
    switch (dwReason)
    {
    case DLL_PROCESS_ATTACH:
        g_hInst = hInstance;
        DisableThreadLibraryCalls(hInstance);
        
        // Add OpenCascade to DLL search path
        SetDllDirectoryA("C:\\opencascade\\opencascade-7.9.3-vc14-64\\win64\\vc14\\bin");
        Log("SetDllDirectory to OCCT bin");
        break;

    case DLL_PROCESS_DETACH:
        Log("DLL_PROCESS_DETACH");
        if (g_pLog) {
            delete g_pLog;
            g_pLog = nullptr;
        }
        break;
    }

    return TRUE;
}
