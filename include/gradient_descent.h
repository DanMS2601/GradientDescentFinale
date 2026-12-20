/*
gradient_descent.h
Autore: Daniele Musolino

Discesa del gradiente per una funzione f(x, y) qualsiasi (ExprFunction).

Formula discesa gradiente:   
- generale: p_{k+1} = p_k - a * grad f(p_k)
- per coordinata x: x_{k+1} = x_k - a * df/dx(x_k, y_k)
- per coordinata y: y_{k+1} = y_k - a * df/dy(x_k, y_k)

A differenza del progetto intermedio, le derivate non sono scritte a mano
ma le approssimiamo con il rapporto incrementale centrato come richiesto (h = 10^-5):
  df/dx ~ ( f(x+h, y) - f(x-h, y) ) / (2h)
  df/dy ~ ( f(x, y+h) - f(x, y-h) ) / (2h)
*/

#ifndef GRADIENT_DESCENT_H
#define GRADIENT_DESCENT_H

#include <string>
#include <vector>

#include "expr_function.h"

// Valore di h usato nel rapporto incrementale (10^-5) (cosi no magic number)
constexpr double GRADIENT_H = 1e-5;

// Un punto della superficie z = f(x, y)
struct Point3 {
    double x;
    double y;
    double z;  // z = f(x, y)
};

// Motivo per cui l'algoritmo si e' fermato
enum class StopReason {
    GradientBelowThreshold,  // Norma del gradiente < T
    MaxIterations,           // Raggiunte N iterazioni
    NonFiniteValue,          // f o gradiente NaN/infinito (punto fuori dal dominio di f)
    Diverged                 // Il passo del gradiente non e' rappresentabile
};

// Risultato finale dell'algoritmo
struct DescentResult {
    double x = 0.0;            // Posizione finale p_E
    double y = 0.0;
    double value = 0.0;        // f(p_E)
    double gradNorm = 0.0;     // Norma del gradiente in p_E
    int iterations = 0;        // Numero di aggiornamenti eseguiti
    StopReason reason = StopReason::MaxIterations;
    std::vector<Point3> path;  // Punti campionati della traiettoria per il disegno
};

// Calcola il gradiente approssimato di f in (x, y).
// gx e gy sono passati per riferimento cosi la funzione puo' restituire entrambi i valori
void numericGradient(ExprFunction& f, double x, double y, double& gx, double& gy);

// Esegue la discesa del gradiente e stampa una riga ogni 10 iterazioni (piu l'ultima).
// f: funzione da percorrere, (x0, y0): punto di partenza, a: passo,
// T: soglia sulla norma del gradiente, N: numero massimo di aggiornamenti
DescentResult gradientDescent(ExprFunction& f, double x0, double y0, double a, double T, int N);

// Frase leggibile per un StopReason, utile per stamparlo a schermo
std::string stopReasonText(StopReason reason);

#endif
