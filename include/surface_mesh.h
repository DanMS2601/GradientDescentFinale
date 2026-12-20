/*
surface_mesh.h
Autore: Daniele Musolino

Costruzione della mesh 3D (griglia di triangoli) per la superficie z = f(x, y)
nel dominio [xmin, xmax] x [ymin, ymax], come richiesto
*/

#ifndef SURFACE_MESH_H
#define SURFACE_MESH_H

#include <vector>

#include "expr_function.h"
#include "gradient_descent.h"  // per riutilizzare struct Point3

// Un triangolo della superficie formato da tre vertici 3D
struct Triangle {
    Point3 a;
    Point3 b;
    Point3 c;
};

// Tutti i triangoli validi della superficie piu' il range di z (utile per i colori
// e per centrare la camera nella vista 3D)
struct SurfaceMesh {
    std::vector<Triangle> triangles;
    double zmin = 0.0;
    double zmax = 0.0;
    bool hasValidPoints = false;  // true se esiste almeno un vertice valido
};

// Campiona f su una griglia regolare di nx * ny punti nel dominio dato.
// Ogni cella viene divisa lungo la diagonale B-C nei triangoli (A, B, C) e (B, D, C).
// I triangoli che contengono almeno un vertice NaN o infinito vengono scartati.
SurfaceMesh buildSurfaceMesh(ExprFunction& f, double xmin, double xmax, double ymin, double ymax, int nx, int ny);

#endif
