#pragma once

#include <string>
#include <memory>
#include <windows.h>

// Forward declarations from OpenCascade
namespace OpenCascade {
    class TopoDS_Shape;
}

// STEP file renderer class
// Uses OpenCascade to read STEP/STP files and render to bitmap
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
    // Initialize OpenCascade
    bool InitOpenCascade();

    // Clear current loaded model
    void ClearModel();

    // Render to DC
    bool RenderToDC(HDC hdc, int width, int height);

    // OpenCascade related - using void* to avoid complex header dependencies
    void* m_occInstance;
    void* m_shape;

    // Model info
    int m_faceCount;
    int m_edgeCount;

    // File path
    std::wstring m_filePath;

    // Initialization flag
    static bool s_initialized;
};
