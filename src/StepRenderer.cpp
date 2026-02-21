#include "StepRenderer.h"
#include <iostream>
#include <cstring>
#include <vector>
#include <cmath>
#include <fstream>

// Helper for file logging
static void LogToFile(const char* msg)
{
    try {
        std::ofstream log("C:\\Users\\cxxyt\\project\\stpyulan\\thumb.log", std::ios::app);
        log << msg << std::endl;
        log.close();
    } catch (...) {}
}

#define LOG(msg) LogToFile(msg)

// OpenCascade headers for STEP reading
#include <OSD_Environment.hxx>
#include <STEPControl_Reader.hxx>
#include <TopoDS_Shape.hxx>
#include <TopExp_Explorer.hxx>
#include <BRep_Builder.hxx>
#include <BRepTools.hxx>
#include <Bnd_Box.hxx>
#include <BRepBndLib.hxx>
#include <BRepMesh_IncrementalMesh.hxx>
#include <BRep_Tool.hxx>
#include <TopExp.hxx>
#include <TopoDS.hxx>
#include <Poly_Triangulation.hxx>

// Standard includes
#include <Standard_Version.hxx>

// Simple triangle rendering
void DrawTriangle(HDC hdc, double x1, double y1, double x2, double y2, double x3, double y3, COLORREF color)
{
    HPEN hPen = CreatePen(PS_SOLID, 1, color);
    HBRUSH hBrush = CreateSolidBrush(color);
    
    SelectObject(hdc, hPen);
    SelectObject(hdc, hBrush);
    
    POINT pts[3];
    pts[0].x = (int)x1;
    pts[0].y = (int)y1;
    pts[1].x = (int)x2;
    pts[1].y = (int)y2;
    pts[2].x = (int)x3;
    pts[2].y = (int)y3;
    
    Polygon(hdc, pts, 3);
    
    DeleteObject(hPen);
    DeleteObject(hBrush);
}

// Project 3D to 2D (simple isometric)
void Project3D(double x, double y, double z, double& x2d, double& y2d, 
               double rotX, double rotY, double scale, int width, int height)
{
    // Rotation
    double x1 = x;
    double y1 = y * cos(rotX) - z * sin(rotX);
    double z1 = y * sin(rotX) + z * cos(rotX);
    
    double x2 = x1 * cos(rotY) + z1 * sin(rotY);
    double y2 = y1;
    double z2 = -x1 * sin(rotY) + z1 * cos(rotY);
    
    // Scale and center
    x2d = width / 2 + x2 * scale;
    y2d = height / 2 - y2 * scale;
}

StepRenderer::StepRenderer()
    : m_occInstance(nullptr)
    , m_shape(nullptr)
    , m_faceCount(0)
    , m_edgeCount(0)
{
}

StepRenderer::~StepRenderer()
{
    ClearModel();
}

bool StepRenderer::s_initialized = false;

bool StepRenderer::InitOpenCascade()
{
    if (s_initialized)
        return true;

    LOG("InitOpenCascade: starting...");
    try
    {
        s_initialized = true;
        LOG("InitOpenCascade: success");
        return true;
    }
    catch (const std::exception& e)
    {
        LOG(("InitOpenCascade: failed - " + std::string(e.what())).c_str());
        return false;
    }
}

void StepRenderer::ClearModel()
{
    if (m_shape)
    {
        delete static_cast<TopoDS_Shape*>(m_shape);
        m_shape = nullptr;
    }
    m_faceCount = 0;
    m_edgeCount = 0;
    m_filePath.clear();
}

bool StepRenderer::LoadFile(const wchar_t* filePath)
{
    LOG("LoadFile: starting...");
    if (!filePath || !InitOpenCascade())
    {
        LOG("LoadFile: InitOpenCascade failed");
        return false;
    }

    ClearModel();
    m_filePath = filePath;

    LOG("LoadFile: reading file...");
    try
    {
        // Convert wide string to standard string
        std::string narrowPath;
        for (size_t i = 0; i < wcslen(filePath); ++i)
        {
            narrowPath += static_cast<char>(filePath[i]);
        }

        // Read STEP file
        STEPControl_Reader reader;
        IFSelect_ReturnStatus status = reader.ReadFile(narrowPath.c_str());

        if (status != IFSelect_RetDone)
        {
            LOG("LoadFile: ReadFile failed");
            return false;
        }

        // Transfer all entities
        reader.TransferRoots();

        // Get the resulting shape
        TopoDS_Shape shape = reader.OneShape();
        if (shape.IsNull())
        {
            LOG("LoadFile: OneShape returned null");
            return false;
        }

        // Count faces and edges
        TopExp_Explorer expFace(shape, TopAbs_FACE);
        for (m_faceCount = 0; expFace.More(); expFace.Next(), ++m_faceCount);

        TopExp_Explorer expEdge(shape, TopAbs_EDGE);
        for (m_edgeCount = 0; expEdge.More(); expEdge.Next(), ++m_edgeCount);

        // Store shape
        m_shape = new TopoDS_Shape(shape);

        char msg[256];
        sprintf_s(msg, "LoadFile: SUCCESS - %d faces, %d edges", m_faceCount, m_edgeCount);
        LOG(msg);

        return true;
    }
    catch (const std::exception& e)
    {
        LOG(("LoadFile: Exception - " + std::string(e.what())).c_str());
        return false;
    }
    catch (...)
    {
        LOG("LoadFile: Unknown exception");
        return false;
    }
}

HBITMAP StepRenderer::RenderThumbnail(int width, int height)
{
    if (m_filePath.empty() || width <= 0 || height <= 0)
        return nullptr;

    // Create memory DC
    HDC hdcMem = CreateCompatibleDC(nullptr);
    if (!hdcMem)
        return nullptr;

    // Create bitmap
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

    // Fill with white background
    HBRUSH hWhiteBrush = CreateSolidBrush(RGB(255, 255, 255));
    RECT rect = { 0, 0, width, height };
    FillRect(hdcMem, &rect, hWhiteBrush);
    DeleteObject(hWhiteBrush);

    // Try to render triangles
    if (!RenderToDC(hdcMem, width, height))
    {
        // Fallback: draw placeholder
        HPEN hPen = CreatePen(PS_SOLID, 2, RGB(100, 100, 100));
        HBRUSH hGrayBrush = CreateSolidBrush(RGB(220, 220, 220));
        
        SelectObject(hdcMem, hPen);
        SelectObject(hdcMem, hGrayBrush);
        
        int margin = width / 4;
        Rectangle(hdcMem, margin, margin, width - margin, height - margin);
        
        SetBkMode(hdcMem, TRANSPARENT);
        SetTextColor(hdcMem, RGB(80, 80, 80));
        DrawText(hdcMem, L"STEP", -1, &rect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        
        DeleteObject(hPen);
        DeleteObject(hGrayBrush);
    }

    SelectObject(hdcMem, hOldBitmap);
    DeleteDC(hdcMem);

    return hBitmap;
}

bool StepRenderer::RenderToDC(HDC hdc, int width, int height)
{
    LOG("RenderToDC: starting...");
    if (m_filePath.empty() || !m_shape)
    {
        LOG("RenderToDC: empty path or no shape");
        return false;
    }

    try
    {
        TopoDS_Shape* pShape = static_cast<TopoDS_Shape*>(m_shape);
        TopoDS_Shape& shape = *pShape;
        LOG("RenderToDC: processing shape...");

        // Compute bounding box
        Bnd_Box boundingBox;
        BRepBndLib::Add(shape, boundingBox);

        if (boundingBox.IsVoid())
        {
            OutputDebugStringA("StepRenderer: Empty bounding box\n");
            return false;
        }

        Standard_Real xMin, yMin, zMin, xMax, yMax, zMax;
        boundingBox.Get(xMin, yMin, zMin, xMax, yMax, zMax);

        double centerX = (xMin + xMax) / 2.0;
        double centerY = (yMin + yMax) / 2.0;
        double centerZ = (zMin + zMax) / 2.0;

        double sizeX = xMax - xMin;
        double sizeY = yMax - yMin;
        double sizeZ = zMax - zMin;
        double maxSize = sizeX;
        if (sizeY > maxSize) maxSize = sizeY;
        if (sizeZ > maxSize) maxSize = sizeZ;

        if (maxSize <= 0)
        {
            OutputDebugStringA("StepRenderer: Invalid size\n");
            return false;
        }

        // Calculate scale to fit
        double margin = 0.8;
        double scale = (std::min(width, height) * margin) / maxSize;

        // Rotation angles for isometric view
        double rotX = 0.5;  // ~30 degrees
        double rotY = 0.7;  // ~40 degrees

        // Create mesh
        BRepMesh_IncrementalMesh mesh(shape, maxSize * 0.02, Standard_True, 0.5);
        mesh.Perform();

        // Draw triangles from each face
        TopExp_Explorer exp(shape, TopAbs_FACE);
        int triangleCount = 0;
        int maxTriangles = 5000;

        for (; exp.More() && triangleCount < maxTriangles; exp.Next())
        {
            TopoDS_Face face = TopoDS::Face(exp.Current());
            
            Handle(Poly_Triangulation) poly = BRep_Tool::Triangulation(face, TopLoc_Location());
            if (poly.IsNull())
                continue;

            for (int i = 1; i <= poly->NbTriangles() && triangleCount < maxTriangles; i++)
            {
                Poly_Triangle tri = poly->Triangle(i);
                Standard_Integer n1, n2, n3;
                tri.Get(n1, n2, n3);

                gp_Pnt p1 = poly->Node(n1);
                gp_Pnt p2 = poly->Node(n2);
                gp_Pnt p3 = poly->Node(n3);

                // Project to 2D
                double x1, y1, x2, y2, x3, y3;
                Project3D(p1.X() - centerX, p1.Y() - centerY, p1.Z() - centerZ,
                          x1, y1, rotX, rotY, scale, width, height);
                Project3D(p2.X() - centerX, p2.Y() - centerY, p2.Z() - centerZ,
                          x2, y2, rotX, rotY, scale, width, height);
                Project3D(p3.X() - centerX, p3.Y() - centerY, p3.Z() - centerZ,
                          x3, y3, rotX, rotY, scale, width, height);

                // Draw triangle with gray color
                DrawTriangle(hdc, x1, y1, x2, y2, x3, y3, RGB(180, 180, 180));
                triangleCount++;
            }
        }

        char msg[256];
        sprintf_s(msg, "RenderToDC: Drew %d triangles", triangleCount);
        LOG(msg);

        if (triangleCount > 0)
        {
            LOG("RenderToDC: SUCCESS");
            return true;
        }
        
        LOG("RenderToDC: no triangles drawn");
        return false;
    }
    catch (const std::exception& e)
    {
        LOG(("RenderToDC: Exception - " + std::string(e.what())).c_str());
        return false;
    }
    catch (...)
    {
        LOG("RenderToDC: Unknown error");
        return false;
    }
}
