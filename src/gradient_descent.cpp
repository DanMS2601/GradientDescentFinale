/*
gradient_descent.cpp
Autore: Daniele Musolino

Implementazione della discesa del gradiente con gradiente numerico.
La struttura del ciclo riprende quella del progetto intermedio.
*/

#include "gradient_descent.h"

#include <cstddef>  // Per size_t
#include <cmath>    // Per sqrt, isfinite
#include <iomanip>  // Per setprecision, setw
#include <iostream>

void numericGradient(ExprFunction& f, double x, double y, double& gx, double& gy) {
    // Ricordiamo che il valore di h usato nel rapporto incrementale e' 10^-5
    const double h = GRADIENT_H;
    // Limite rapporto incrementale centrato
    gx = (f.eval(x + h, y) - f.eval(x - h, y)) / (2.0 * h);
    gy = (f.eval(x, y + h) - f.eval(x, y - h)) / (2.0 * h);
}

DescentResult gradientDescent(ExprFunction& f, double x0, double y0, double a, double T, int N) {
    DescentResult result;
    const std::size_t maxPathPoints = 10000;
    int pathStride = 1;
    // Posizione corrente (parte da p_0)
    double x = x0; 
    double y = y0;
    // Contatore delle iterazioni
    int k = 0;      

    std::cout << std::scientific << std::setprecision(6);

    // Ad ogni giro si valuta posizione e si decide se fermarsi o fare un passo
    while (true) {
        double val = f.eval(x, y);  // f(p_k)
        double gx = 0.0;
        double gy = 0.0;
        numericGradient(f, x, y, gx, gy);
        double norm = std::sqrt(gx * gx + gy * gy);  // ||grad f(p_k)||

        // Condizioni di arresto: con un NaN il confronto (norm < T) da false,
        // quindi controlliamo il caso non finito a parte e per primo
        bool diverged = (x + GRADIENT_H == x || x - GRADIENT_H == x ||
                         y + GRADIENT_H == y || y - GRADIENT_H == y);
        bool nonFinite = !(std::isfinite(val) && std::isfinite(norm));
        bool belowThreshold = (norm < T);
        bool maxReached = (k >= N);
        bool stop = nonFinite || diverged || belowThreshold || maxReached;

        // Salviamo punti validi a intervalli regolari e sempre l'ultimo
        if (std::isfinite(val) && (k % pathStride == 0 || stop)) {
            if (result.path.size() == maxPathPoints) {
                std::vector<Point3> sampledPath;
                sampledPath.reserve(maxPathPoints / 2);
                for (std::size_t i = 0; i < result.path.size(); i += 2) {
                    sampledPath.push_back(result.path[i]);
                }
                result.path.swap(sampledPath);
                pathStride *= 2;
            }
            result.path.push_back(Point3{x, y, val});
        }

        // Stampa ogni 10 iterazioni e anche all'ultima
        if (k % 10 == 0 || stop) {
            std::cout << "k=" << std::setw(5) << k
                      << "  p=(" << x << ", " << y << ")"
                      << "  f=" << val
                      << "  |grad|=" << norm << "\n";
        }

        // Se si ferma salviamo lo stato finale e il motivo dello stop
        if (stop) {
            result.x = x;
            result.y = y;
            result.value = val;
            result.gradNorm = norm;
            result.iterations = k;
            if (nonFinite) {
                result.reason = StopReason::NonFiniteValue;
            } else if (diverged) {
                result.reason = StopReason::Diverged;
            } else if (belowThreshold) {
                result.reason = StopReason::GradientBelowThreshold;
            } else {
                result.reason = StopReason::MaxIterations;
            }
            return result;
        }

        // Aggiornamento posizione corrente e contatore p_{k+1} = p_k - a * grad f(p_k)
        x = x - a * gx;
        y = y - a * gy;
        k = k + 1;
    }
}

// In base al motivo dello stop stampiamo un messaggio di feedback
std::string stopReasonText(StopReason reason) {
    switch (reason) {
        case StopReason::GradientBelowThreshold:
            return "norma del gradiente sotto la soglia (convergenza)";
        case StopReason::MaxIterations:
            return "raggiunto il numero massimo di iterazioni";
        case StopReason::NonFiniteValue:
            return "valore non finito (NaN o infinito): funzione non definita nel punto";
        case StopReason::Diverged:
            return "passo del gradiente non rappresentabile: precisione numerica insufficiente";
    }
    return "motivo sconosciuto"; // Si spera di non arrivarci :|
}
