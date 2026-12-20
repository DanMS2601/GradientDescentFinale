/*
user_input.h
Autore: Daniele Musolino

Lettura da terminale dei parametri del programma con controllo degli errori.
*/

#ifndef USER_INPUT_H
#define USER_INPUT_H

#include <string>

// Tutti i dati che l'utente deve fornire da terminale, di default a 0 per evitare spazzatura
struct UserInput {
    std::string expression;   // la funzione f(x, y)
    double x0 = 0.0;          // punto di partenza p_0 = (x0, y0)
    double y0 = 0.0;
    double step = 0.0;        // passo a
    double threshold = 0.0;   // soglia T sulla norma del gradiente
    int maxIter = 0;          // numero massimo di aggiornamenti N
    double xmin = 0.0;        // dominio di visualizzazione [xmin, xmax] x [ymin, ymax]
    double xmax = 0.0;
    double ymin = 0.0;
    double ymax = 0.0;
};

// Chiede all'utente tutti i dati uno alla volta, se si inserisce un valore non valido
// lo si richiede senza crashare, si lancia std::runtime_error solo se l'input finisce
// prima del previsto (es. file di input troppo corto se passato da terminale)
UserInput readUserInput();

#endif
