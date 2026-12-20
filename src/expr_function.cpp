/*
expr_function.cpp
Autore: Daniele Musolino

Implementazione di ExprFunction, unico file del progetto che include
exprtk.hpp (e quindi l'unico lento da compilare).
*/

#include "expr_function.h"
#include <stdexcept>  // per lanciare std::runtime_error
#include "exprtk.hpp"


ExprFunction::ExprFunction(const std::string& text): x{0.0}, y{0.0}, symbols{new exprtk::symbol_table<double>}, expr{new exprtk::expression<double>} {
    
    // Registriamo i nomi che l'espressione puo' usare usando il metodo
    // add_variable(nome, variabile), ossia "quando trovi "x" nel testo, usa variabile x"
    symbols->add_variable("x", x);
    // Analogo per y
    symbols->add_variable("y", y);
    // Aggiunge qualche costante come ad esempio "pi" o "e"...
    symbols->add_constants();  

    // Colleghiamo la tabella dei nomi all'espressione.
    expr->register_symbol_table(*symbols);

    // Il parser legge il testo e riempie l'espressione, la usiamo come locale 
    // non come membro perche' serve solo qui
    exprtk::parser<double> parser;
    if (!parser.compile(text, *expr)) {
        // Se lanciamo un'eccezione dal costruttore i due unique_ptr vengono
        // distrutti automaticamente, cosi evitiamo i memory leak .
        throw std::runtime_error("Espressione non valida: " + parser.error());
    }
}

// Gli unique_ptr liberano la memoria da soli, non c'e' bisogno di scrivere nulla
ExprFunction::~ExprFunction() {}

double ExprFunction::eval(double x, double y) {
    // Scriviamo il punto nelle variabili che ExprTk conosce
    this->x = x;
    this->y = y;
    // E chiediamo il valore dell'espressione in quel punto.
    return expr->value();
}