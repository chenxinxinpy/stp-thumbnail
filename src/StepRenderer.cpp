/**
 * StepRenderer.cpp - STEP 3D Thumbnail Renderer
 * 
 * Flow:
 * 1. LoadFile() - saves file path
 * 2. RenderThumbnail() - calls Python script to render 3D model
 * 3. Python uses trimesh/stl-thumb to load STEP and render BMP
 * 4. GDI+ loads the BMP into HBITMAP
 * 5. If fails, falls back to simple cube placeholder
 * 
 * DEBUG: Check C:\Users\cxxyt\project\stpyulan\thumb.log for execution trace
 */

#include "StepRenderer.h"
#include <windows.h>
#include <process.h>
#include <fstream>
#include <string>
#include <gdiplus.h>

#pragma comment(lib, "gdiplus.lib")

// GDI+ token (global for cleanup)
static Gdiplus::GdiplusStartupInput g_gdiplusStartupInput;
static ULONG_PTR g_gdiplusToken = 0;

// Initialize GDI+
static void InitGDIPlus()
{
    if (g_gdiplusToken == 0) {
        g_gdiplusStartupInput.GdiplusVersion = 1;
        g_gdiplusStartupInput.DebugEventCallback = nullptr;
        g_gdiplusStartupInput.SuppressBackgroundThread = FALSE;
        g_gdiplusStartupInput.SuppressExternalCodecs = FALSE;
        Gdiplus::GdiplusStartup(&g_gdiplusToken, &g_gdiplusStartupInput, nullptr);
    }
}

// Load image using GDI+ and convert to HBITMAP
static HBITMAP LoadImageGDIPlus(const wchar_t* filePath, int targetWidth, int targetHeight)
{
    InitGDIPlus();
    
    // Load image using GDI+
    Gdiplus::Image* image = Gdiplus::Image::FromFile(filePath);
    if (!image || image->GetLastStatus() != Gdiplus::Ok) {
        if (image) delete image;
        return nullptr;
    }
    
    // Get original dimensions
    int origWidth = image->GetWidth();
    int origHeight = image->GetHeight();
    
    // Calculate scaling to fit target size while maintaining aspect ratio
    float scaleX = (float)targetWidth / origWidth;
    float scaleY = (float)targetHeight / origHeight;
    float scale = (scaleX < scaleY) ? scaleX : scaleY;
    
    int finalWidth = (int)(origWidth * scale);
    int finalHeight = (int)(origHeight * scale);
    
    // Create a bitmap to draw into
    HDC hdcScreen = GetDC(nullptr);
    HDC hdcMem = CreateCompatibleDC(hdcScreen);
    HBITMAP hBitmap = CreateCompatibleBitmap(hdcScreen, targetWidth, targetHeight);
    HBITMAP hOldBitmap = (HBITMAP)SelectObject(hdcMem, hBitmap);
    
    // Fill with white background
    RECT rect = {0, 0, targetWidth, targetHeight};
    HBRUSH hWhiteBrush = CreateSolidBrush(RGB(255, 255, 255));
    FillRect(hdcMem, &rect, hWhiteBrush);
    DeleteObject(hWhiteBrush);
    
    // Draw the image centered
    Gdiplus::Graphics graphics(hdcMem);
    graphics.SetInterpolationMode(Gdiplus::InterpolationModeHighQualityBicubic);
    graphics.DrawImage(image, 
        (targetWidth - finalWidth) / 2, (targetHeight - finalHeight) / 2, 
        finalWidth, finalHeight);
    
    // Cleanup
    SelectObject(hdcMem, hOldBitmap);
    DeleteDC(hdcMem);
    ReleaseDC(nullptr, hdcScreen);
    delete image;
    
    return hBitmap;
}

// Log helper - writes to thumb.log
static void LogToFile(const char* msg)
{
    try {
        std::ofstream log("C:\\Users\\cxxyt\\project\\stpyulan\\thumb.log", std::ios::app);
        log << msg << std::endl;
        log.close();
    } catch (...) {}
}

#define LOG(msg) LogToFile(msg)

//=============================================================================
// Constructor/Destructor
//=============================================================================

StepRenderer::StepRenderer()
    : m_faceCount(0)
    , m_edgeCount(0)
{
}

StepRenderer::~StepRenderer()
{
    ClearModel();
}

// Static member - initialization flag
bool StepRenderer::s_initialized = false;

//=============================================================================
// Initialization
//=============================================================================

/**
 * Initialize the renderer
 * Current implementation: Python backend (OpenCascade DLL failed to load)
 * 
 * Returns: true if initialized successfully
 */
bool StepRenderer::InitOpenCascade()
{
    if (s_initialized)
        return true;
    
    LOG("StepRenderer: Using Python backend");
    s_initialized = true;
    return true;
}

/**
 * Clear model data
 */
void StepRenderer::ClearModel()
{
    m_faceCount = 0;
    m_edgeCount = 0;
    m_filePath.clear();
}

//=============================================================================
// File Loading
//=============================================================================

/**
 * Load STEP file
 * Simply saves the file path - actual rendering happens in RenderThumbnail()
 * 
 * Params: filePath - full path to STEP file (wide char, Unicode)
 * Returns: true = success, false = failed
 */
bool StepRenderer::LoadFile(const wchar_t* filePath)
{
    LOG("LoadFile: starting...");
    if (!filePath || !InitOpenCascade())
    {
        LOG("LoadFile: Init failed");
        return false;
    }

    ClearModel();
    m_filePath = filePath;

    LOG("LoadFile: SUCCESS");
    return true;
}

//=============================================================================
// Thumbnail Rendering - CORE FUNCTION
//=============================================================================

/**
 * Render thumbnail - CORE FUNCTION
 * 
 * Workflow:
 * 1. Create temp file paths (BMP output, STEP copy)
 * 2. Copy STEP file to temp with .stp extension (trimesh needs .stp extension)
 * 3. Build Python command line
 * 4. Execute Python script (step_thumbnail.py)
 * 5. Check if BMP was created
 * 6. Load BMP using GDI+
 * 7. If LoadImage fails, fallback to RenderFallback()
 * 8. Cleanup temp files
 * 
 * Params:
 *   width - thumbnail width in pixels
 *   height - thumbnail height in pixels
 * Returns: HBITMAP or nullptr on failure
 */
HBITMAP StepRenderer::RenderThumbnail(int width, int height)
{
    LOG("RenderThumbnail: starting...");
    
    // Validate parameters
    if (m_filePath.empty() || width <= 0 || height <= 0)
    {
        LOG("RenderThumbnail: invalid params");
        return nullptr;
    }

    //-------------------------------------------------------------------------
    // Step 1: Prepare temp file paths
    //-------------------------------------------------------------------------
    
    wchar_t tempPath[MAX_PATH];      // BMP output path
    wchar_t tempDir[MAX_PATH];        // Windows Temp directory
    wchar_t stepTempPath[MAX_PATH];   // Copied STEP file path
    
    // Get Windows temp directory
    if (!GetTempPathW(MAX_PATH, tempDir))
    {
        LOG("RenderThumbnail: GetTempPath failed");
        return nullptr;
    }
    
    // Create unique temp file names
    // Format: C:\Users\cxxyt\AppData\Local\Temp\step_thumb_<threadID>.bmp
    swprintf_s(tempPath, L"%sstep_thumb_%d.bmp", tempDir, GetCurrentThreadId());
    // Format: C:\Users\cxxyt\AppData\Local\Temp\step_temp_<threadID>.stp
    swprintf_s(stepTempPath, L"%sstep_temp_%d.stp", tempDir, GetCurrentThreadId());
    
    LOG("RenderThumbnail: temp paths created");

    //-------------------------------------------------------------------------
    // Step 2: Copy STEP file to temp location
    // Problem: Windows Shell may pass .tmp extension
    // Solution: trimesh only recognizes .stp/.step extensions
    //-------------------------------------------------------------------------
    
    if (!CopyFileW(m_filePath.c_str(), stepTempPath, FALSE))
    {
        LOG("RenderThumbnail: CopyFile failed");
        return RenderFallback(width, height);
    }

    LOG("RenderThumbnail: STEP file copied to temp");

    //-------------------------------------------------------------------------
    // Step 3: Build Python command line
    //-------------------------------------------------------------------------
    
    // Convert wide string to UTF-8 narrow string
    char narrowPath[MAX_PATH * 2];
    char narrowOutput[MAX_PATH * 2];
    
    WideCharToMultiByte(CP_UTF8, 0, stepTempPath, -1, narrowPath, sizeof(narrowPath), nullptr, nullptr);
    WideCharToMultiByte(CP_UTF8, 0, tempPath, -1, narrowOutput, sizeof(narrowOutput), nullptr, nullptr);

    // Output is already .png (stl-thumb outputs PNG)
    char pngOutput[MAX_PATH * 2];
    strcpy_s(pngOutput, narrowOutput);
    
    // Build complete Python command
    // Format: "C:\Program Files\Python312\python.exe" "script.py" "<input>" "<output>"
    std::string cmd = "\"C:\\Program Files\\Python312\\python.exe\" \"C:\\Users\\cxxyt\\project\\stpyulan\\step_thumbnail.py\" \"";
    cmd += narrowPath;
    cmd += "\" \"";
    cmd += pngOutput;
    cmd += "\"";

    LOG(("RenderThumbnail: Running Python: " + cmd).c_str());

    //-------------------------------------------------------------------------
    // Step 4: Execute Python script
    //-------------------------------------------------------------------------
    
    STARTUPINFOA si = {};
    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESTDHANDLES | STARTF_USESHOWWINDOW;
    si.wShowWindow = SW_HIDE;  // Hide Python window
    
    // Create pipes to capture stdout/stderr
    SECURITY_ATTRIBUTES sa = {sizeof(SECURITY_ATTRIBUTES), nullptr, TRUE};
    HANDLE hStdoutRd, hStdoutWr;
    HANDLE hStderrRd, hStderrWr;
    
    if (!CreatePipe(&hStdoutRd, &hStdoutWr, &sa, 0) ||
        !CreatePipe(&hStderrRd, &hStderrWr, &sa, 0))
    {
        LOG("RenderThumbnail: CreatePipe failed");
        return RenderFallback(width, height);
    }
    
    si.hStdOutput = hStdoutWr;
    si.hStdError = hStderrWr;
    
    PROCESS_INFORMATION pi = {};
    
    // Create process to run Python script
    // CREATE_NO_WINDOW = hide console window
    if (!CreateProcessA(nullptr, (LPSTR)cmd.c_str(), nullptr, nullptr, TRUE, 
                        CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi))
    {
        LOG("RenderThumbnail: CreateProcess failed");
        CloseHandle(hStdoutRd);
        CloseHandle(hStdoutWr);
        CloseHandle(hStderrRd);
        CloseHandle(hStderrWr);
        return RenderFallback(width, height);
    }
    
    // Close write handles in parent
    CloseHandle(hStdoutWr);
    CloseHandle(hStderrWr);
    
    // Wait for Python to complete (max 30 seconds)
    // Large STEP files may need more time
    WaitForSingleObject(pi.hProcess, 30000);
    
    //-------------------------------------------------------------------------
    // Step 5: Read Python output
    //-------------------------------------------------------------------------
    
    char buffer[4096];
    DWORD bytesRead;
    std::string output;
    
    // Read stdout
    while (ReadFile(hStdoutRd, buffer, sizeof(buffer) - 1, &bytesRead, nullptr) && bytesRead > 0)
    {
        buffer[bytesRead] = 0;
        output += buffer;
    }
    // Read stderr
    while (ReadFile(hStderrRd, buffer, sizeof(buffer) - 1, &bytesRead, nullptr) && bytesRead > 0)
    {
        buffer[bytesRead] = 0;
        output += buffer;
    }
    
    // Close all handles
    CloseHandle(hStdoutRd);
    CloseHandle(hStderrRd);
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
    
    // Log Python output (contains vertex/face counts)
    if (!output.empty())
    {
        LOG(("RenderThumbnail: Python output: " + output).c_str());
    }

    //-------------------------------------------------------------------------
    // Step 6: Check if BMP was created
    //-------------------------------------------------------------------------
    
    WIN32_FILE_ATTRIBUTE_DATA attrs = {};
    if (!GetFileAttributesExW(tempPath, GetFileExInfoStandard, &attrs))
    {
        LOG("RenderThumbnail: BMP not created - Python may have failed");
        return RenderFallback(width, height);
    }

    LOG("RenderThumbnail: BMP created, loading...");

    //-------------------------------------------------------------------------
    // Step 7: Load the BMP file using GDI+
    // Using GDI+ because LoadImageW fails with certain BMP formats
    //-------------------------------------------------------------------------
    
    LOG(("RenderThumbnail: Loading image with GDI+: " + std::string(pngOutput)).c_str());
    
    // Use GDI+ to load the image (supports BMP, PNG, JPEG, etc.)
    HBITMAP hBitmap = LoadImageGDIPlus(tempPath, width, height);
    
    if (!hBitmap)
    {
        LOG("RenderThumbnail: GDI+ LoadImage failed");
        
        // Debug: check if file exists
        if (GetFileAttributesExW(tempPath, GetFileExInfoStandard, &attrs))
        {
            LOG("RenderThumbnail: BMP file exists but GDI+ LoadImage failed");
        }
        
        return RenderFallback(width, height);
    }

    //-------------------------------------------------------------------------
    // Step 8: Resize if needed
    //-------------------------------------------------------------------------
    
    if (width != height)
    {
        HBITMAP hResized = (HBITMAP)CopyImage(hBitmap, IMAGE_BITMAP, width, height, 0x00000004);
        DeleteObject(hBitmap);
        hBitmap = hResized;
    }

    //-------------------------------------------------------------------------
    // Step 9: Cleanup temp files
    //-------------------------------------------------------------------------
    
    DeleteFileW(tempPath);     // Delete BMP
    DeleteFileW(stepTempPath); // Delete copied STEP

    LOG("RenderThumbnail: SUCCESS");
    return hBitmap;
}

//=============================================================================
// Fallback Rendering - Placeholder
//=============================================================================

/**
 * Fallback rendering - when Python rendering fails
 * Creates simple 3D cube wireframe as placeholder
 * 
 * Params:
 *   width - thumbnail width
 *   height - thumbnail height
 * Returns: HBITMAP or nullptr on failure
 */
HBITMAP StepRenderer::RenderFallback(int width, int height)
{
    LOG("RenderFallback: creating placeholder...");
    
    // Create memory DC
    HDC hdcMem = CreateCompatibleDC(nullptr);
    if (!hdcMem)
        return nullptr;

    // Create 32-bit RGBA bitmap
    BITMAPINFO bmi = {};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = width;
    bmi.bmiHeader.biHeight = -height;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    void* bits = nullptr;
    HBITMAP hBitmap = CreateDIBSection(hdcMem, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!hBitmap)
    {
        DeleteDC(hdcMem);
        return nullptr;
    }

    HBITMAP hOldBitmap = (HBITMAP)SelectObject(hdcMem, hBitmap);

    // Draw gradient background
    for (int y = 0; y < height; y++)
    {
        int r = 30 + (y * 50 / height);
        int g = 50 + (y * 80 / height);
        int b = 100 + (y * 155 / height);
        
        for (int x = 0; x < width; x++)
        {
            ((COLORREF*)bits)[y * width + x] = RGB(r, g, b);
        }
    }

    // Draw 3D cube wireframe
    int cx = width / 2;
    int cy = height / 2;
    int s = height / 3;

    // Cube vertices
    struct Point3D { int x, y, z; };
    Point3D verts[8] = {
        {-s, -s, -s}, {s, -s, -s}, {s, s, -s}, {-s, s, -s},
        {-s, -s, s}, {s, -s, s}, {s, s, s}, {-s, s, s}
    };

    double angleX = 0.6;
    double angleY = 0.8;

    // 3D to 2D projection
    auto project = [&](int x, int y, int z) -> POINT {
        double x1 = x * cos(angleY) - z * sin(angleY);
        double z1 = x * sin(angleY) + z * cos(angleY);
        double y1 = y * cos(angleX) - z1 * sin(angleX);
        
        POINT p;
        p.x = (int)(cx + x1 * 0.8);
        p.y = (int)(cy - y1 * 0.8);
        return p;
    };

    POINT projected[8];
    for (int i = 0; i < 8; i++)
        projected[i] = project(verts[i].x, verts[i].y, verts[i].z);

    // Draw edges
    HPEN hPen = CreatePen(PS_SOLID, 2, RGB(200, 220, 255));
    SelectObject(hdcMem, hPen);

    int edges[12][2] = {
        {0,1}, {1,2}, {2,3}, {3,0},
        {4,5}, {5,6}, {6,7}, {7,4},
        {0,4}, {1,5}, {2,6}, {3,7}
    };

    for (int i = 0; i < 12; i++)
    {
        MoveToEx(hdcMem, projected[edges[i][0]].x, projected[edges[i][0]].y, nullptr);
        LineTo(hdcMem, projected[edges[i][1]].x, projected[edges[i][1]].y);
    }

    // Draw vertices
    HBRUSH hWhiteBrush = CreateSolidBrush(RGB(255, 255, 255));
    SelectObject(hdcMem, hWhiteBrush);
    for (int i = 0; i < 8; i++)
    {
        Ellipse(hdcMem, projected[i].x - 4, projected[i].y - 4, 
                       projected[i].x + 4, projected[i].y + 4);
    }

    // Draw filename
    std::wstring filename = m_filePath;
    size_t pos = filename.find_last_of(L"\\/");
    if (pos != std::wstring::npos) 
        filename = filename.substr(pos + 1);
    
    // Bottom overlay
    HBRUSH hOverlay = CreateSolidBrush(RGB(0, 0, 0));
    RECT overlayRect = {0, height - 40, width, height};
    SelectObject(hdcMem, hOverlay);
    SetBkMode(hdcMem, TRANSPARENT);
    SetTextColor(hdcMem, RGB(255, 255, 255));
    DrawTextW(hdcMem, filename.c_str(), -1, &overlayRect, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_PATH_ELLIPSIS);

    // Draw STEP badge
    RECT badgeRect = {width - 60, 10, width - 10, 30};
    FillRect(hdcMem, &badgeRect, hWhiteBrush);
    DrawTextW(hdcMem, L"STEP", -1, &badgeRect, DT_CENTER | DT_VCENTER);

    // Cleanup
    DeleteObject(hPen);
    DeleteObject(hWhiteBrush);
    DeleteObject(hOverlay);
    SelectObject(hdcMem, hOldBitmap);
    DeleteDC(hdcMem);

    LOG("RenderFallback: DONE");
    return hBitmap;
}
