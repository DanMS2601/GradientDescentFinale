/*
user_input.cpp
Autore: Daniele Musolino

Lettura e controllo dell'input da terminale. Leggiamo sempre una riga intera
con std::getline e poi la convertiamo, cosi un input sbagliato (es. "a" al
posto di un numero) non manda in errore std::cin.
*/

#include "user_input.h"

#include <cmath>      // Per isfinite, floor
#include <iostream>
#include <stdexcept>  // Per runtime_error
#include <string>

#include "expr_function.h"

// Funzioni di uso interno (servono solo qui, non sono nell'header)

// Stampa il prompt e legge una riga intera. Se l'input finisce (EOF) lancia
// un'eccezione per evitare che i cicli di riprova girino all'infinito
std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) {
        throw std::runtime_error("Input terminato prima del previsto");
    }
    // Se il file di input arriva da windows le righe finiscono con '\r':
    // lo togliamo, altrimenti il numero sembrerebbe non valido
    if (!line.empty() && line.back() == '\r') {
        line.pop_back();
    }
    return line;
}

// Prova a convertire il testo in un double finito.
// Ritorna true e salva il numero in "value" se va bene, altrimenti false
bool parseDouble(const std::string& line, double& value) {
    try {
        std::size_t pos = 0;           // Quanti caratteri ha letto stod
        value = std::stod(line, &pos); // Lancia eccezione se non e' un numero
        // Dopo il numero ammettiamo solo spazi: "3abc" e' un errore
        while (pos < line.size() && (line[pos] == ' ' || line[pos] == '\t')) {
            pos = pos + 1;
        }
        if (pos != line.size()) {
            return false;
        }
        return std::isfinite(value);   // Scarta "inf" e "nan"
    } catch (std::exception&) {
        // stod lancia invalid_argument o out_of_range 
        return false;
    }
}

// Chiede un numero qualsiasi finche' non ne viene inserito uno valido
double readDouble(const std::string& prompt) {
    while (true) {
        double value = 0.0;
        if (parseDouble(readLine(prompt), value)) {
            return value;
        }
        std::cout << "  Valore non valido: serve un numero (es. 1.5). Riprova.\n";
    }
}

// Chiede un numero strettamente maggiore di zero
double readPositiveDouble(const std::string& prompt) {
    while (true) {
        double value = readDouble(prompt);
        if (value > 0.0) {
            return value;
        }
        std::cout << "  Il valore deve essere maggiore di zero. Riprova.\n";
    }
}

// Chiede un numero intero maggiore o uguale a 1
int readPositiveInt(const std::string& prompt) {
    const double MAX_INT_ACCEPTED = 1e9;  // Evita numeri troppo grandi per un int
    while (true) {
        double value = readDouble(prompt);
        if (value >= 1.0 && value <= MAX_INT_ACCEPTED && value == std::floor(value)) {
            return static_cast<int>(value);
        }
        std::cout << "  Serve un numero intero maggiore o uguale a 1. Riprova.\n";
    }
}

// Chiede minimo e massimo di un intervallo controllando che lo < hi.
// Passiamo lo e hi per riferimento per restituire entrambi i valori
void readInterval(const std::string& name, double& lo, double& hi) {
    while (true) {
        lo = readDouble("  " + name + " minimo: ");
        hi = readDouble("  " + name + " massimo: ");
        if (lo < hi) {
            return;
        }
        std::cout << "  Il minimo deve essere minore del massimo. Riprova.\n";
    }
}

// Funzione pubblica
UserInput readUserInput() {
    UserInput input;

    // Per verificare l'espressione proviamo a costruire un ExprFunction:
    // se la formula e' sbagliata lancia un'eccezione che catturiamo qui
    while (true) {
        input.expression = readLine("Funzione f(x, y) (es. x^2 + y^2): ");
        try {
            ExprFunction test(input.expression);
            break;  // Se tutto ok usciamo dal ciclo
        } catch (std::runtime_error& e) {
            std::cout << "  " << e.what() << "\n  Riprova.\n";
        }
    }

    std::cout << "Punto iniziale:\n";
    input.x0 = readDouble("  x0: ");
    input.y0 = readDouble("  y0: ");

    input.step = readPositiveDouble("Passo a (>0): ");
    input.threshold = readPositiveDouble("Soglia T sulla norma del gradiente (>0): ");
    input.maxIter = readPositiveInt("Numero massimo di aggiornamenti N (intero >=1): ");

    std::cout << "Intervalli di visualizzazione:\n";
    readInterval("x", input.xmin, input.xmax);
    readInterval("y", input.ymin, input.ymax);

    return input;
}
