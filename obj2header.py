#!/usr/bin/env python3
"""
Prevede Wavefront OBJ (z Blenderu) na C++ hlavickovy soubor ve stejnem formatu
jako tree.h, sphere.h, plain.h:

    const float nazev[N] = { x,y,z, nx,ny,nz,  x,y,z, nx,ny,nz, ... };

Kazdy vrchol ma 6 cisel (pozice + normala), trojuhelniky jdou za sebou
(kresli se glDrawArrays(GL_TRIANGLES, 0, pocet_vrcholu)).

Pouziti:
    python obj2header.py login.obj login.h login_model
"""
import argparse
import math
import sys


def resolve(index, count):
    # OBJ indexy jsou od 1, zaporne se pocitaji od konce
    return index - 1 if index > 0 else count + index


def parse_obj(path):
    positions, normals, faces = [], [], []
    with open(path, encoding="utf-8", errors="ignore") as f:
        for line in f:
            parts = line.split()
            if not parts:
                continue
            if parts[0] == "v":
                positions.append(tuple(float(x) for x in parts[1:4]))
            elif parts[0] == "vn":
                normals.append(tuple(float(x) for x in parts[1:4]))
            elif parts[0] == "f":
                face = []
                for token in parts[1:]:
                    items = token.split("/")
                    vi = resolve(int(items[0]), len(positions))
                    ni = None
                    if len(items) >= 3 and items[2] != "":
                        ni = resolve(int(items[2]), len(normals))
                    face.append((vi, ni))
                faces.append(face)
    return positions, normals, faces


def face_normal(a, b, c):
    u = (b[0] - a[0], b[1] - a[1], b[2] - a[2])
    v = (c[0] - a[0], c[1] - a[1], c[2] - a[2])
    n = (u[1] * v[2] - u[2] * v[1],
         u[2] * v[0] - u[0] * v[2],
         u[0] * v[1] - u[1] * v[0])
    length = math.sqrt(n[0] ** 2 + n[1] ** 2 + n[2] ** 2) or 1.0
    return (n[0] / length, n[1] / length, n[2] / length)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("input")
    ap.add_argument("output")
    ap.add_argument("name", nargs="?", default="model")
    ap.add_argument("--no-normalize", action="store_true",
                    help="nepresouvat do pocatku a nemenit velikost")
    args = ap.parse_args()

    positions, normals, faces = parse_obj(args.input)
    if not positions or not faces:
        sys.exit("V souboru nejsou zadne vrcholy nebo plochy.")

    # Vycentrovani do pocatku a zmenseni, aby model lezel v rozsahu [-1, 1]
    center, scale = (0.0, 0.0, 0.0), 1.0
    if not args.no_normalize:
        mins = [min(p[i] for p in positions) for i in range(3)]
        maxs = [max(p[i] for p in positions) for i in range(3)]
        center = tuple((mins[i] + maxs[i]) / 2 for i in range(3))
        half = max((maxs[i] - mins[i]) / 2 for i in range(3)) or 1.0
        scale = 1.0 / half

    vertices = []  # kazdy prvek = 6 cisel
    for face in faces:
        # polygony s vice nez 3 vrcholy se rozdeli na trojuhelniky (vějíř)
        for k in range(1, len(face) - 1):
            tri = [face[0], face[k], face[k + 1]]
            pts = [positions[vi] for vi, _ in tri]
            fn = face_normal(*pts)
            for (vi, ni), p in zip(tri, pts):
                n = normals[ni] if ni is not None and ni < len(normals) else fn
                vertices.append((
                    (p[0] - center[0]) * scale,
                    (p[1] - center[1]) * scale,
                    (p[2] - center[2]) * scale,
                    n[0], n[1], n[2]))

    with open(args.output, "w", encoding="utf-8") as out:
        out.write("// Vygenerovano z %s skriptem obj2header.py\n" % args.input)
        out.write("// Vrcholu: %d, vykresleni: glDrawArrays(GL_TRIANGLES, 0, %d);\n"
                  % (len(vertices), len(vertices)))
        out.write("// Format vrcholu: x, y, z, nx, ny, nz\n\n")
        out.write("const float %s[%d] = {\n" % (args.name, len(vertices) * 6))
        for i, v in enumerate(vertices):
            line = ", ".join("%.5ff" % x for x in v)
            out.write("    " + line + (",\n" if i < len(vertices) - 1 else "\n"))
        out.write("};\n")

    print("Hotovo: %d vrcholu (%d trojuhelniku) -> %s"
          % (len(vertices), len(vertices) // 3, args.output))


if __name__ == "__main__":
    main()
