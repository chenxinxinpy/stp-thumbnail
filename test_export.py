#!/usr/bin/env python3
import trimesh

# Load STEP file
scene = trimesh.load(r"C:\Users\cxxyt\project\stpyulan\test.stp")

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

print(f"Vertices: {len(mesh.vertices)}, Faces: {len(mesh.faces)}")

# Export to OBJ
mesh.export(r"C:\Users\cxxyt\project\stpyulan\test_cube.obj")
print("Exported to OBJ")
