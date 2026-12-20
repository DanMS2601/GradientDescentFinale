PROGETTO FINALE - DISCESA DEL GRADIENTE (Corso di Laboratorio di Programmazione)

0. COMPILAZIONE ED ESECUZIONE
Per compilare utilizzando CMake (assicurarsi che exprtk.hpp sia presente in extern/include):

- mkdir -p build     // Crea cartella di build 
- cd build           // Entra in cartella di build
- cmake ..           // Configura il progetto e genera il Makefile
- make               // Compila il codice e genera l'eseguibile

Per eseguire il programma (sempre dalla cartella build):

- Input manuale dei valori da terminale (scomodo e lento):

  ./gradient_descent

- Input da file (piu' veloce e consigliato):
  Nella cartella funzioniPronte/ sono presenti 10 file .txt già pronti con
  funzioni e parametri di test (si possono anche modificare liberamente i valori
  all'interno dei file). Per avviare il programma con uno di essi:

  ./gradient_descent < ../funzioniPronte/test_paraboloide.txt

Comandi pronti per comodita':
- ./gradient_descent < ../funzioniPronte/test_paraboloide.txt   // Paraboloide classico
- ./gradient_descent < ../funzioniPronte/onde.txt               // Funzione a onde sin(x)*cos(y)
- ./gradient_descent < ../funzioniPronte/test_sella.txt         // Punto di sella (esce dal dominio)
- ./gradient_descent < ../funzioniPronte/stazionario.txt        // Punto gia' stazionario (converge a k=0)
- ./gradient_descent < ../funzioniPronte/max_iterazioni.txt     // Arresto per numero max di iterazioni
- ./gradient_descent < ../funzioniPronte/ellittico.txt          // Paraboloide ellittico
- ./gradient_descent < ../funzioniPronte/gaussiana.txt          // Buca gaussiana rovesciata
- ./gradient_descent < ../funzioniPronte/cono.txt               // Cono smussato
- ./gradient_descent < ../funzioniPronte/doppio_minimo.txt      // Funzione a doppio minimo
- ./gradient_descent < ../funzioniPronte/cratere.txt            // Cratere circolare

Formato dei file .txt in funzioniPronte/ (per sapere cosa si sta modificando):
  Riga 1  -> Funzione f(x, y)
  Riga 2  -> x0 (coordinata x del punto iniziale)
  Riga 3  -> y0 (coordinata y del punto iniziale)
  Riga 4  -> Passo di apprendimento (learning rate)
  Riga 5  -> Soglia sulla norma del gradiente
  Riga 6  -> Numero massimo di iterazioni
  Riga 7  -> xmin (estremo inferiore dominio x)
  Riga 8  -> xmax (estremo superiore dominio x)
  Riga 9  -> ymin (estremo inferiore dominio y)
  Riga 10 -> ymax (estremo superiore dominio y)

Altre note:
- Nel disegno verra' visualizzato il grafico della funzione entro il dominio inserito,
  la discesa del gradiente (bianco), il punto di partenza (verde), il punto di arrivo che 
  coincide col minimo trovato (rosso). Se il punto iniziale e' gia' stazionario, il marker
  e' viola per indicare che partenza e arrivo coincidono.
- Per limitare la memoria, la traiettoria viene campionata e contiene al massimo 10.000 punti.
- Si puo animare la discesa con apposito tasto in alto nella finestra oppure premendo 'R' 
- Si puo chiudere la finestra grafica con 'Esc'
- Si puo resettare la visuale iniziale per comodita' con apposito tasto in alto nella finestra oppure premendo 'C' 
- Si puo modificare lo zoom con la rotella del mouse

1. COMPONENTI DEL GRUPPO E CONTRIBUTI
Ogni file sorgente contiene nell'intestazione iniziale il nome dell'autore 
- Daniele Musolino:
- Gioele Tamellini: 
- Tea Vukatana: 

2. DESCRIZIONE E SCELTE DI PROGETTAZIONE
Il software ricerca il minimo locale di una qualsiasi funzione f C1 inserita
come espressione testuale da standard input, utilizzando l'algoritmo di discesa
del gradiente (gradient descent) e visualizzando la superficie 3D e il percorso seguito

Scelte principali:
- Ereditarieta' non utilizzata volutamente, poiche' la gerarchia del progetto e' semplice
  e una singola classe ExprFunction per ExprTk risulta piu' chiara;
  
- Parsing matematico: implementato tramite la libreria header-only ExprTk
  (exprtk::symbol_table<double>, exprtk::parser<double>, exprtk::expression<double>)
  con x e y come variabili indipendenti.
- Calcolo del gradiente: poiché ExprTk non supporta la derivazione simbolica,
  le derivate parziali sono approssimate con la formula delle differenze finite
  centrate con passo h = 1e-5:
    df/dx ≈ (f(x + h, y) - f(x - h, y)) / (2h)
    df/dy ≈ (f(x, y + h) - f(x, y - h)) / (2h)
- Grafica 3D: realizzata con OpenGL 2.1 e GLFW.
  - Superficie: campionamento su griglia regolare del dominio [xmin, xmax] x [ymin, ymax]
    suddividendo ogni cella in due triangoli (A-B-C e B-D-C) tramite GL_TRIANGLES.
    I triangoli con vertici non validi o non finiti vengono omessi.
  - Traiettoria: disegnata con GL_LINE_STRIP in un colore contrastante rispetto
    alla superficie. Il disegno si interrompe se il percorso esce dal dominio
    visualizzato, segnalandolo all'utente.
  - Punti di partenza e arrivo: evidenziati tramite GL_POINTS.

- Struttura del progetto:
  /esempi           -> i 2 esempi richiesti dalla consegna
  /extern/include   -> header exprtk.hpp
  /funzioniPronte   -> elenco di file .txt per test gia' pronti
  /include          -> file header (.h)
  /src              -> file sorgente (.cpp)
  CMakeLists.txt    -> file di configurazione CMake (C++11, flag -O2)
  README.txt        -> documentazione e istruzioni di compilazione/uso

3. DIPENDENZE E AMBIENTE DI SVILUPPO
Ambiente di riferimento: Macchina virtuale Ubuntu 24.04 del corso.
Requisiti:
- Compilatore g++ con supporto standard C++11
- CMake
- OpenGL e GLFW 3.3 (gia' installati in laboratorio, altrimenti installa a casa)
- ExprTk (header singolo exprtk.hpp da scaricare dal repository ufficiale)


4. INPUT RICHIESTI E TEST DI VERIFICA
All'avvio il programma richiede da riga di comando:
- Espressione matematica f(x, y) 
- Punto iniziale (x0, y0)
- Passo di apprendimento (learning rate / step size)
- Soglia sulla norma del gradiente
- Numero massimo di aggiornamenti (iterazioni)
- Intervalli di visualizzazione per x e y

Caso di test consigliato dalla consegna:
- Funzione: x^2 + y^2
- Punto iniziale: (1.7, -1.45)
- Passo: 0.18
- Dominio: [-2, 2] x [-2, 2]
- Soglia gradiente: 0.01
- Max aggiornamenti: 50
Risultato atteso: la traiettoria scende lungo il paraboloide verso il minimo (0, 0).

Altri test eseguiti:
- Funzioni del progetto intermedio (confronto output numerico)
- Punto iniziale già stazionario
- Caso di arresto per raggiungimento del numero massimo di iterazioni
- Espressione matematica non valida (gestione errore di parsing)

5. PROMEMORIA (prima di consegnare cancella)
Prima di caricare su Moodle verificare che:
- Non siano presenti file eseguibili ne la cartella `build/` nell'archivio zip;
- Ogni file sorgente abbia il commento iniziale con il nome dell'autore;
- Siano inclusi 2 esempi di esecuzione completi (input, output terminale e screenshot della finestra grafica);

