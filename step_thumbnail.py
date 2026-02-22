#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
step_thumbnail.py - STEP文件缩略图渲染脚本

工作流程:
1. 接收输入: STEP/STP文件路径
2. 使用 trimesh 加载 STEP 文件
3. 导出为临时 STL 文件
4. 调用 stl-thumb.exe 渲染 STL 为 PNG
5. 输出 PNG 文件

用法:
    python step_thumbnail.py <输入文件> <输出PNG>
"""

import sys
import os
import tempfile
import subprocess
import trimesh


def load_step_file(filepath):
    """
    加载 STEP 文件

    参数:
        filepath: STEP 文件路径
    返回:
        trimesh.Trimesh 对象
    """
    print(f"Loading STEP file: {filepath}")

    # 使用 trimesh 加载 STEP 文件
    # trimesh 会自动检测文件格式
    try:
        scene = trimesh.load(filepath)

        # 处理 scene 对象 - 可能是 Scene 或 Trimesh
        if isinstance(scene, trimesh.Trimesh):
            mesh = scene
        elif hasattr(scene, "geometry"):
            # Scene 包含多个 geometry，合并它们
            geometries = []
            for name, geom in scene.geometry.items():
                if isinstance(geom, trimesh.Trimesh):
                    geometries.append(geom)

            if not geometries:
                raise ValueError("No mesh geometry found in STEP file")

            # 合并所有 mesh
            mesh = trimesh.util.concatenate(geometries)
        else:
            raise ValueError(f"Unknown object type: {type(scene)}")

        print(f"Loaded: {len(mesh.vertices)} vertices, {len(mesh.faces)} faces")
        return mesh

    except Exception as e:
        print(f"Error loading STEP file: {e}", file=sys.stderr)
        raise


def export_to_stl(mesh, output_path):
    """
    将 mesh 导出为 STL 格式

    参数:
        mesh: trimesh.Trimesh 对象
        output_path: 输出 STL 文件路径
    """
    print(f"Exporting to STL: {output_path}")
    mesh.export(output_path)
    print(f"STL exported successfully")


def render_with_stl_thumb(stl_path, output_png, width=256, height=256):
    """
    使用 stl-thumb 渲染 STL 文件为 PNG

    参数:
        stl_path: STL 文件路径
        output_png: 输出 PNG 路径
        width: 宽度像素
        height: 高度像素

    返回:
        bool: 渲染是否成功
    """
    # stl-thumb 可执行文件路径
    stl_thumb_exe = r"C:\Program Files\stl-thumb\stl-thumb.exe"

    # 检查 stl-thumb 是否存在
    if not os.path.exists(stl_thumb_exe):
        # 尝试在项目目录中查找
        alt_path = r"C:\Users\cxxyt\project\stpyulan\stl-thumb.exe"
        if os.path.exists(alt_path):
            stl_thumb_exe = alt_path
        else:
            raise FileNotFoundError(f"stl-thumb.exe not found at {stl_thumb_exe}")

    print(f"Rendering with stl-thumb: {stl_path} -> {output_png}")

    # 构建 stl-thumb 命令
    # stl-thumb 用法: stl-thumb.exe <input.stl> <output.png> [options]
    cmd = [
        stl_thumb_exe,
        stl_path,
        output_png,
        "-s", str(width),   # 尺寸 (正方形)
        "-b", "ffffffff",  # 背景色 (白色不透明)
        "-f", "BMP"        # 输出格式 BMP
    ]

    print(f"Running: {' '.join(cmd)}")

    try:
        result = subprocess.run(cmd, capture_output=True, text=True, timeout=30)

        if result.returncode != 0:
            print(f"stl-thumb error: {result.stderr}", file=sys.stderr)
            return False

        print(f"stl-thumb output: {result.stdout}")
        return True

    except subprocess.TimeoutExpired:
        print("stl-thumb timeout", file=sys.stderr)
        return False
    except Exception as e:
        print(f"Error running stl-thumb: {e}", file=sys.stderr)
        return False


def main():
    """
    主函数

    命令行参数:
        sys.argv[1]: 输入 STEP 文件路径
        sys.argv[2]: 输出 PNG 文件路径
    """
    if len(sys.argv) < 3:
        print("Usage: python step_thumbnail.py <input.step> <output.png>")
        sys.exit(1)

    input_step = sys.argv[1]
    # 强制使用 .bmp 扩展名 (C++ LoadImageW 需要 BMP 格式)
    output_bmp = os.path.splitext(sys.argv[2])[0] + ".bmp"

    print(f"=== STEP Thumbnail Renderer ===")
    print(f"Input: {input_step}")
    print(f"Output: {output_bmp}")

    # 验证输入文件存在
    if not os.path.exists(input_step):
        print(f"Error: Input file not found: {input_step}", file=sys.stderr)
        sys.exit(1)

    try:
        # 步骤 1: 加载 STEP 文件
        mesh = load_step_file(input_step)

        # 步骤 2: 创建临时 STL 文件
        # 使用与输出相同的目录，确保有写入权限
        temp_stl = tempfile.mktemp(suffix=".stl")
        try:
            # 步骤 3: 导出为 STL
            export_to_stl(mesh, temp_stl)

            # 步骤 4: 使用 stl-thumb 渲染
            success = render_with_stl_thumb(temp_stl, output_bmp)

            if not success:
                print("Error: stl-thumb rendering failed", file=sys.stderr)
                sys.exit(1)

            # 验证输出文件
            if os.path.exists(output_bmp):
                print(f"Success! BMP created: {output_bmp}")
                file_size = os.path.getsize(output_bmp)
                print(f"BMP file size: {file_size} bytes")
            else:
                print("Error: Output BMP not created", file=sys.stderr)
                sys.exit(1)

        finally:
            # 清理临时 STL 文件
            if os.path.exists(temp_stl):
                os.remove(temp_stl)
                print(f"Cleaned up temp STL: {temp_stl}")

    except Exception as e:
        print(f"Error: {e}", file=sys.stderr)
        import traceback

        traceback.print_exc()
        sys.exit(1)


if __name__ == "__main__":
    main()
