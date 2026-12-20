/*
viewer.h
Autore: Daniele Musolino

Finestra grafica OpenGL/GLFW per visualizzare in 3D la superficie z = f(x, y),
la traiettoria della discesa del gradiente e i punti di partenza e arrivo.
*/

#ifndef VIEWER_H
#define VIEWER_H

#include <vector>
#include <string>

#include "gradient_descent.h"  // Per struct Point3
#include "surface_mesh.h"      // Per struct SurfaceMesh



// Apre la finestra 3D e rimane in attesa finche' l'utente non la chiude (o preme Esc).
// - mesh: triangoli della superficie z = f(x, y) nel dominio [xmin, xmax] x [ymin, ymax]
// - path: sequenza dei punti visitati dalla discesa del gradiente
// - xmin, xmax, ymin, ymax: limiti della regione visualizzata
// - expr nome della funzione
void showViewer(const SurfaceMesh& mesh, const std::vector<Point3>& path, double xmin, double xmax, double ymin, double ymax, const std::string& expr);


#endif
