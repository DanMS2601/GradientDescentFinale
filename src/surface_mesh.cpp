/*
surface_mesh.cpp
Autore: Daniele Musolino

Implementazione del campionamento su griglia regolare e della costruzione
della mesh di triangoli per la superficie z = f(x, y).
*/

#include "surface_mesh.h"

#include <cmath>  // Per isfinite

// Controlla che tutte le coordinate del punto siano finite (no NaN, no inf)
bool isValidPoint(const Point3& p) {
    return std::isfinite(p.x) && std::isfinite(p.y) && std::isfinite(p.z);
}

SurfaceMesh buildSurfaceMesh(ExprFunction& f, double xmin, double xmax, double ymin, double ymax, int nx, int ny) {
    SurfaceMesh mesh;

    // Servono almeno 2 punti per lato per poter formare almeno una cella
    if (nx < 2 || ny < 2) {
        return mesh;
    }

    // Griglia 2D dei vertici campionati: ny righe x nx colonne
    std::vector<std::vector<Point3>> grid(ny, std::vector<Point3>(nx));
    const double dx = (xmax - xmin) / static_cast<double>(nx - 1);
    const double dy = (ymax - ymin) / static_cast<double>(ny - 1);

    for (int i = 0; i < ny; ++i) {
        double y = ymin + i * dy;
        for (int j = 0; j < nx; ++j) {
            double x = xmin + j * dx;
            double z = f.eval(x, y);
            grid[i][j] = Point3{x, y, z};

            // Aggiorniamo zmin e zmax solo sui punti validi
            if (std::isfinite(z)) {
                if (!mesh.hasValidPoints) {
                    mesh.zmin = z;
                    mesh.zmax = z;
                    mesh.hasValidPoints = true;
                } else {
                    if (z < mesh.zmin) mesh.zmin = z;
                    if (z > mesh.zmax) mesh.zmax = z;
                }
            }
        }
    }

    // Costruiamo i due triangoli per ogni cella lungo la diagonale B-C
    for (int i = 0; i < ny - 1; ++i) {
        for (int j = 0; j < nx - 1; ++j) {
            const Point3& A = grid[i][j];
            const Point3& B = grid[i][j + 1];
            const Point3& C = grid[i + 1][j];
            const Point3& D = grid[i + 1][j + 1];

            if (isValidPoint(A) && isValidPoint(B) && isValidPoint(C)) {
                mesh.triangles.push_back(Triangle{A, B, C});
            }
            if (isValidPoint(B) && isValidPoint(D) && isValidPoint(C)) {
                mesh.triangles.push_back(Triangle{B, D, C});
            }
        }
    }

    return mesh;
}
