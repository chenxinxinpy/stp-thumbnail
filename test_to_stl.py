#!/usr/bin/env python3
import trimesh

# Load OBJ
scene = trimesh.load(r"C:\Users\cxxyt\project\stpyulan\test_cube.obj")

if isinstance(scene, trimesh.Trimesh):
    mesh = scene
elif hasattr(scene, "geometry"):
    for name, geom in scene.geometry.items():
        if isinstance(geom, trimesh.Trimesh):
            mesh = geom
            break
else:
    print("No mesh found")
    exit(1)

# Export to STL
mesh.export(r"C:\Users\cxxyt\project\stpyulan\test_cube.stl")
print("Exported to STL")
