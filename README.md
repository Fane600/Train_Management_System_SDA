# Continut functii.c:

-IntrL: Functie care introduce un element in lista si reface legaurile. Elementul este initializat cu "#" ca in cerinta;

-MOVE_RIGHT: Functie care muta pointer-ul mecanic la urmatorul element din lista;

-MOVE_LEFT: -MOVE_RIGHT: Functie care muta pointer-ul mecanic la elementul precedent din lista;

-InitL: Functie de initializare a unei liste cu santinela. Santinela are ca informatie caracterul '\0'. In plus fata de functia obisnuita de initializare setam si pozitia mecanicului;

-CLEAR_CELL: Elibereaza memoria celululei unde pointeaza mecanicul. Ne folosim de un auxiliar pentru a elibera memoria;

-CLEAR_ALL: Elibereaza toate celulele inafara de una pentru a aduce "trenul" la starea initiala. Se foloseste de apeluri repetate ale functiei "CLEAR_CELL";

-WRITE: Schimba campul info al celulei curente unde pointeaza mecanicul cu caracterul "x";

-SHOW_CURRENT: Arata informatia din celula unde pointeaza mecanicul;

-SHOW: Afiseaza intreaga lista si pozitia unde se afla mecanicul

-INSERT_RIGHT: Adauga o celula la dreapta celulei unde este mecanicul facand legaturile corespunzatoare;

-INSERT_RIGHT: Adauga o celula la stanga celulei unde este mecanicul facand legaturile corespunzatoare. In plus daca in stanga se afla santinela afiseaza un mesaj de eroare;

-SEARCH: Cauta un sir de caractere dat in lista noastra. Nu salvam informatia nicaieri, ci lucram direct pe lista. O parcurgem celula cu celula, iar in acelasi timp parcurgem sirul caracter cu caracter. Facem verificarile corespunzatoare, iar daca indexul k ajunge la finalul sirului inseamna ca am gasit in interioul listei sirul cautat. "SEARCH" porneste de la mecanic si se opreste tot la el;

-SEARCH_RIGHT: Acelasi lucru ca "SEARCH" doar ca ne oprim cand ajungem la santinela;

-SEARCH_LEFT: Acelasi principiu ca "SEARCH" doar ca facem cautarea in stanga in loc de dreapta si ne oprim tot la santinela;

-InitQ: Functie de initializare a unei cozi;

-IntrQ: Functie de introducere a unei element in coada;

-DistrugereQ: Elibereaza memoria din coada;

-SWITCH: Inverseaza ordinea elementelor din coada prin a reface legaturile.




# Continut tfunctii.h:

-struct celula: este o structura pentru celulele din tren(lista dublu inlantuita cu santinela), care are pointeri spre elementul urmator si cel precedent si de asemenea retine un caracter "info";

-struct celula2: este o structura pentru celulele din coada care este la fel ca "struct celula", inafara de faptul ca retine un sir de caractere "info";

-struct trenulet: structura pentru tren care are pointer la lista si la mecanic;

-struct coada: structura pentru coada cu pointeri la primul si ultimul element din coada.



# main.c:

Ne folosim de if else-uri pentru a verifica ce comanda este introdusa. In functie de tipul comenzii o introducem in coada sau o executam imediat. Verificam intai toate comenzile care nu au parametru, ceea ce inseamna ca daca nu se executa niciun if care le verifica pe acestea, comanda are parametru asa ca folosim "strtok" pentru a indentifica comanda si parametrul. La final eliberam toata memoria.


# Punctaj:
100/100p
Bonus: 20/20p



