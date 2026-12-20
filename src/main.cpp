/*
main.cpp
Autore: Daniele Musolino

Programma principale: legge i dati da terminale, esegue la discesa del
gradiente e stampa il risultato. 
*/

#include <exception>
#include <iomanip>
#include <iostream>

#include "expr_function.h"
#include "gradient_descent.h"
#include "user_input.h"
#include "surface_mesh.h"
#include "viewer.h"

int main() {
    // Mettiamo tutto dentro un try: se qualcosa lancia un'eccezione (es. input finito)
    // la catturiamo qui e usciamo con un messaggio chiaro senza crashare
    try {
        // 1) Lettura e controllo dell'input
        UserInput in = readUserInput();

        // Riepilogo dei parametri letti (utile quando l'input arriva da file .txt)
        std::cout << "\n\n--- Parametri inseriti ---\n";
        std::cout << "Funzione: " << in.expression << "\n";
        std::cout << "Punto iniziale: (" << in.x0 << ", " << in.y0 << ")\n";
        std::cout << "Passo: " << in.step << "  Soglia: " << in.threshold << "  Max iter: " << in.maxIter << "\n";
        std::cout << "Dominio: [" << in.xmin << ", " << in.xmax << "] x [" << in.ymin << ", " << in.ymax << "]\n";

        // 2) Creazione della funzione (l'espressione e' gia stata controllata)
        ExprFunction f(in.expression);

        // 3) Discesa del gradiente (stampa ogni 10 iterazioni e l'ultima)
        std::cout << "\n--- Discesa del gradiente ---\n";
        DescentResult r = gradientDescent(f, in.x0, in.y0, in.step, in.threshold, in.maxIter);

        // 4) Risultato finale, la discesa lascia cout in notazione scientifica, quindi qui lo riportiamo al formato normale
        std::cout << std::defaultfloat << std::setprecision(6);
        std::cout << "\nPosizione finale pE=(" << r.x << ", " << r.y << ")"
                  << "  f(pE)=" << r.value << "\n"
                  << "Iterazioni eseguite: " << r.iterations << "\n"
                  << "Motivo di arresto: " << stopReasonText(r.reason) << "\n"
                  << "Punti salvati nella traiettoria: " << r.path.size() << "\n";

        // 5) Costruzione della mesh 3D e apertura della finestra grafica
        const int nx = 60;
        const int ny = 60;

        SurfaceMesh mesh = buildSurfaceMesh(f, in.xmin, in.xmax,
                                            in.ymin, in.ymax, nx, ny);

        if (!mesh.hasValidPoints) {
            std::cout << "\nAvviso: nessun punto valido trovato nel dominio per disegnare la superficie.\n";
        }

        std::cout << "\nApertura finestra 3D (premi Esc per chiudere)...\n";
        showViewer(mesh, r.path, in.xmin, in.xmax, in.ymin, in.ymax, in.expression);

    } catch (std::exception& e) {
        std::cerr << "Errore: " << e.what() << "\n";
        return 1;
    }
    return 0;
}
