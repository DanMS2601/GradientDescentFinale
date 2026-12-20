/*
expr_function.h
Autore: Daniele Musolino

Classe ExprFunction: rappresenta una funzione f(x, y) scritta come TESTO 
(es. "x^2 + y^2"), dentro ci interfacciamo con la libreria ExprTk (scaricata da github), 
ma chi usa questa classe da fuori vedra' solo il costruttore ed eval()
 

Esempio d'uso:
ExprFunction f("x^2 + y^2");
double v = f.eval(2.0, 3.0);      (v varra' 13)
*/

#ifndef EXPR_FUNCTION_H
#define EXPR_FUNCTION_H

#include <memory>  // per usare smart pointer (unique)
#include <string>

/*
Usiamo una dichiarazione anticipata per dire al compilatore che
queste due classi template esistono, senza includere exprtk.hpp.
Questo perche' exprtk.hpp e' molto grande e includerlo qui lo farebbe
ricompilare in ogni file che include questo header, rallentando di 
molto la compilazione. Lo includeremo solo in expr_function.cpp cosi che
venga compilato 1 volta solo velocizzando il programma
*/
namespace exprtk {
template <typename T> class symbol_table;
template <typename T> class expression;
}

class ExprFunction {
public:
    // Costruttore, se il testo non e' una espressione valida lanciamo std::runtime_error
    //  e con "explicit" evitiamo conversioni implicite string -> ExprFunction 
    explicit ExprFunction(const std::string& text);

    // Distruttore
    ~ExprFunction();

    // Vietiamo la copia perche' ExprTk non memorizza il VALORE di x e y ma il
    // loro indirizzo, una copia punterebbe alle variabili originali
    ExprFunction(const ExprFunction&) = delete;
    ExprFunction& operator=(const ExprFunction&) = delete;

    // Calcola f(x, y), il risultato puo essere NaN o infinito
    // (es. log(-1) oppure 1/0) e chi chiama deve controllarlo con std::isfinite
    double eval(double x, double y);

private:
    double x;  
    double y;
    // Smart pointer alla tabella dei simboli 
    std::unique_ptr<exprtk::symbol_table<double>> symbols_;  
    // Smart pointer all'espressione matematica gia preparata da ExprTk
    std::unique_ptr<exprtk::expression<double>> expr_;       
};

#endif  