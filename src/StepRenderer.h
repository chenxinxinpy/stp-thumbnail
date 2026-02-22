#pragma once

#include <string>
#include <memory>
#include <windows.h>

// STEP file renderer class
// Uses Python backend to render STEP/STP files to bitmap
class StepRenderer
{
public:
    StepRenderer();
    ~StepRenderer();

    // Load STEP/STP file
    // Return: true=success, false=failed
    bool LoadFile(const wchar_t* filePath);

    // Render thumbnail
    // width, height: output image dimensions
    // Return: HBITMAP, must be deleted with DeleteObject after use
    HBITMAP RenderThumbnail(int width, int height);

    // Get model info
    int GetFaceCount() const { return m_faceCount; }
    int GetEdgeCount() const { return m_edgeCount; }

private:
    // Initialize renderer
    bool InitOpenCascade();

    // Clear current loaded model
    void ClearModel();

    // Fallback rendering when Python is not available
    HBITMAP RenderFallback(int width, int height);

    // Model info
    int m_faceCount;
    int m_edgeCount;

    // File path
    std::wstring m_filePath;

    // Initialization flag
    static bool s_initialized;
};
