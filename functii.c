/*Lepadatu Octavian-Stefan 313CB*/
#include "tfunctii.h"

//  Functie pentru a introduce un vagon in tren (o celula in coada)
int IntrL(TLista c) { 
    TCelula *aux = (TCelula*)malloc(sizeof(TCelula));
    //  Verificam daca alocarea de memorie s-a efectuat cu succes
    if (!aux)
        return 0;
    //  Initializam info-ul celulei adaugate cu '#'    
    aux->info = '#';
    // Facem legaturile 
    aux->urm = c;
    aux->pre = c->pre;
    c->pre->urm = aux;
    c->pre = aux;
    //  Returnam 1 daca s-a efectuat introducerea cu succes
    return 1;
}

//  Mutarea la dreapta a mecanicului
void MOVE_RIGHT(TLista c, TLista *mecanic) {
    //  Verificam daca cand mutam mecanicul ajungem pe santinela si in caz afirmativ introducem o noua celula in coada
    if ((*mecanic)->urm == c) {
        IntrL(c);
    }
    //  Mutam mecanicul
    *mecanic = (*mecanic)->urm;
}
//  Mutarea la stanga a mecanicului
void MOVE_LEFT(TLista c, TLista *mecanic) {
    // Mutam mecanicul 
    *mecanic = (*mecanic)->pre;
    //  Verificam daca ajungem cu pointerul mecanic pe santinela,
    //  in caz afirmativ mergem la ultima celula din coada (celula din stanga santinelei)
    if ((*mecanic) == c) {
        *mecanic = c->pre;
    }
}
//  Functie de initializare a listei pentru tren (cu santinela)
TLista InitL(TLista *mecanic) {
    TLista s;
    s = (TLista)malloc(sizeof(TCelula));
    //  Verificam daca reuseste alocarea de memorie
    if (!s) {
        return NULL;
    }
    //  Initializam santinela si facem legaturile
    s->info = '\0';
    s->urm = s;
    s->pre = s;
    //  Introducem un element in coada
    IntrL(s);
    //  Initializam adresa mecanicului care va pointa la singurul vagon (singura celula)
    *mecanic = s->urm;
    return s;
}

// Functie de eliminare a celulei unde se afla mecanicul
void CLEAR_CELL(TLista c, TLista *mecanic) {
    //  Mutam mecanicul pe pozitia din stanga pozitiei sale initiale
    *mecanic = (*mecanic)->pre;
    //  Luam un auxiliar care va pointa spre celula care trebuie eliminata
    TLista aux = (*mecanic)->urm;
    //  Refacem legaturile
    aux->urm->pre = *mecanic;
    (*mecanic)->urm = aux->urm;
    //  Egalam cu NULL legaturile celulei care trebuie eliminate si in final eliberam memoria acesteia
    aux->urm = NULL;
    aux->pre = NULL;
    free(aux);
    //  Tratam cazul in care mecanicul ajunge pe santinela
    if ((*mecanic) == c) {
        *mecanic = (*mecanic)->pre;
    }

}
//  Functie de dezalocare memorie si aducere tren in starea initiala
void CLEAR_ALL(TLista *c, TLista *mecanic) {
    //  Ducem mecanicul pe primul vagon
    *mecanic = (*c)->urm;
    //  Folosim apelari repetate ale functiei CLEAR_CELL pentru a elibera toate celule
    while((*c)->pre != *mecanic) {
        TLista aux = (*c)->pre;
        CLEAR_CELL(*c, &aux);
    }
    //  Reinitializem trenul
    (*mecanic)->info = '#';
}
//  Functie de rescriere a info-ului unei celule
void WRITE(char x, TLista mecanic) {
    mecanic->info = x;
}
//  Fucntie de afisare a inscriptiei vagonului in care se afla mecanicul
void SHOW_CURRENT(TLista mecanic, FILE *f) {
    fprintf(f, "%c\n", mecanic->info);
}
//  Functie de afisare a intregului tren
void SHOW(TTren t, FILE *f) {
    //  p este un auxiliar pe care il folosim pentru parcurgere
    TCelula *p = t->lista->urm;
    //  Facem parcurgerea pana ajungem la santinela
    while (p != t->lista) {
        //  Verificam daca in vagonul pe care il afisam se afla mecanicul si facem afisarea
        if (p == t->mecanic) {
            fprintf(f, "|%c|", p->info);
        } else {
            fprintf(f, "%c", p->info);
        }
        p = p->urm;
    }
    fprintf(f, "\n");
}
//  Inserarea unui vagon nou in dreapta pozitiei mecanicului si mutarea acestuia in noul vagon
void INSERT_RIGHT(TLista c, TLista *mecanic, char x) {
    //  Inserarea predata la curs + mutarea mecanicului
    TLista aux = (TLista)malloc(sizeof(TCelula));
    aux->info = x;
    aux->urm = (*mecanic)->urm;
    aux->pre = *mecanic;
    (*mecanic)->urm = aux;
    aux->urm->pre = aux;
    //  Mutarea
    MOVE_RIGHT(c, mecanic);
}
//  Inserarea unui vagon nou in stanga pozitiei mecanicului si mutarea acestuia in noul vagon daca este posibil
void INSERT_LEFT(TLista *mecanic, TLista c, char x, FILE *f) {
    //  Verificam daca in stanga mecanicului se afla santinela
    if ((*mecanic)->pre != c) {
        //  Inserarea predata la curs + mutarea mecanicului
        TLista aux = (TLista)malloc(sizeof(TCelula));
        aux->info = x;
        aux->urm = *mecanic;
        aux->pre = (*mecanic)->pre;
        (*mecanic)->pre->urm = aux;
        (*mecanic)->pre = aux;
        //  Mutarea
        *mecanic = (*mecanic)->pre;
    } else {
        //  Cazul in care santinela se afla in stanga mecanicului
        fprintf(f, "ERROR\n");
    }

}

//  Functia de cautare circulara
void SEARCH(TLista c, TLista *mecanic, char *x, FILE *f) {
    int i;
    //  k este indexul al carui caracter din sirul x trebuie verificat
    int k = 0;
    //  Testam daca caracterul de pe pozitia mecanicului este bun
    if ((*mecanic)->info == x[k]) {
            k++;
    }
    //  Parcurgem trenul pana ajungem din nou la mecanic
    TCelula *poz = (*mecanic)->urm;
    //  Verificam daca ajungem pe santinela si mai mergem inca o pozitie in caz afirmativ
    if (poz == c) {
        poz = poz->urm;
    } 
    while(poz != *mecanic) {
        //  Cazul in care nu gasim ce caracter ne trebuie
        //  Verificam cate din literele de dupa prima litera verificata si corecta 
        //  inca corespund cu sirul si resetam la acel numar
        if (poz->info != x[k]) {
            TCelula *pozaux = poz;
            int kaux = 0;
            //  Mergem pe a doua litera din secventa anterioara
            for(i = 0; i < k - 1; i++) {
                pozaux = pozaux->pre;
                //  Caz special cu santinela
                if (pozaux == c) {
                    pozaux= pozaux->pre;
                }
            }
            //  Verificam cate litere sunt bune
            for(i = 0; i < k - 1; i++) {
                if (pozaux->info == x[kaux]) {
                    kaux++;
                }
                pozaux=pozaux->urm;
                //  Caz special cu santinela
                if (pozaux == c) {
                    pozaux = pozaux->urm;
                }
            }
            //  Ii dam lui k noua valoare
            k = kaux;
        }
        //  Verificare daca caracterul din vagonul pe care il verificam coincide cu cel de pe pozitia k a sirului x
        if (poz->info == x[k]) {
            //  Crestem indexul
            k++;
            //  Verificam daca am ajuns la finalul sirului
            if (x[k]=='\0') {
                //  Mutam mecanicul la prima pozitie a primului sir gasit in tren si oprim while-ul
                for (i = 0; i < strlen(x) - 1; i++) {
                    poz = poz->pre;
                    if (poz == c) {
                    poz = poz->pre;
                    }
                }
                *mecanic = poz;
                return;
            }
        }
        //  Trecem la pozitia urmatoare
        poz = poz->urm;
        //  Verificam daca ajungem pe santinela si mai mergem inca o pozitie in caz afirmativ
        if (poz == c) {
            poz = poz->urm;
        }
    }
    //  In caz ca iese din while inseamna ca sirul nu a fost gasit si afisam eroare
    fprintf(f, "ERROR\n");
}

//  Functia de cautare spre dreapta pana in santinela
void SEARCH_RIGHT(TLista c, TLista *mecanic, char *x, FILE *f) {
    int i;
    //  k este indexul al carui caracter din sirul x trebuie verificat
    int k = 0;
    //  Testam daca caracterul de pe pozitia mecanicului este bun
    if ((*mecanic)->info == x[k]) {
            k++;
    }
    //  Parcurgem trenul pana ajungem la santinela
    TCelula *poz = (*mecanic)->urm;
    while(poz != c) {
        //  Cazul in care nu gasim ce caracter ne trebuie
        //  Verificam cate din literele de dupa prima litera verificata si corecta 
        //  inca corespund cu sirul si resetam la acel numar
        if (poz->info != x[k]) {
            TCelula *pozaux = poz;
            int kaux = 0;
            //  Mergem pe a doua litera din secventa anterioara
            for (i = 0; i < k - 1; i++) {
                pozaux = pozaux->pre;
            }
            //  Verificam cate litere sunt bune
            for (i = 0; i < k - 1; i++) {
                if (pozaux->info == x[kaux]) {
                    kaux++;
                }
                pozaux = pozaux->urm;
            }
            //  Ii dam lui k noua valoare
            k = kaux;
        }
        //  Verificare daca caracterul din vagonul pe care il verificam coincide cu cel de pe pozitia k a sirului x
        if (poz->info == x[k]) {
            //  Crestem indexul
            k++;
            //  Verificam daca am ajuns la finalul sirului
            if (x[k]=='\0') {
                *mecanic = poz;
                return;
            }
        }
        //  Trecem la pozitia urmatoare
        poz = poz->urm;
    }
    //  In caz ca iese din while inseamna ca sirul nu a fost gasit si afisam eroare
    fprintf(f, "ERROR\n");
}

//  Functia de cautare spre stanga pana in santinela
void SEARCH_LEFT(TLista c, TLista *mecanic, char *x, FILE *f) {
    int i;
    //  k este indexul al carui caracter din sirul x trebuie verificat
    int k = 0;
    //  Testam daca caracterul de pe pozitia mecanicului este bun
    if ((*mecanic)->info == x[k]) {
            k++;
    }
    //  Parcurgem trenul pana ajungem la santinela
    TCelula *poz = (*mecanic)->pre;
    while(poz != c) {
        //  Cazul in care nu gasim ce caracter ne trebuie
        //  Verificam cate din literele de dupa prima litera verificata si corecta 
        //  inca corespund cu sirul si resetam la acel numar
        if (poz->info != x[k]) {
            TCelula *pozaux = poz;
            int kaux = 0;
            //  Mergem pe a doua litera din secventa anterioara
            for (i = 0; i < k - 1; i++) {
                pozaux = pozaux->urm;
            }
            //  Verificam cate litere sunt bune
            for (i = 0; i < k - 1; i++) {
                if (pozaux->info == x[kaux]) {
                    kaux++;
                }
                pozaux = pozaux->pre;
            }
            //  Ii dam lui k noua valoare
            k = kaux;
        }
        //  Verificare daca caracterul din vagonul pe care il verificam coincide cu cel de pe pozitia k a sirului x
        if (poz->info == x[k]) {
            //  Crestem indexul
            k++;
            //  Verificam daca am ajuns la finalul sirului
            if (x[k]=='\0') {
                *mecanic = poz;
                return;
            }
        }
        //  Trecem la pozitia urmatoare
        poz = poz->pre;
    }
    //  In caz ca iese din while inseamna ca sirul nu a fost gasit si afisam eroare
    fprintf(f, "ERROR\n");
}

//  Functie de initiere a cozii
TQueue InitQ() {
    TQueue coada = (TQueue)malloc(sizeof(TMarime));
    coada->primul = NULL;
    coada->ultimul = NULL;
    return coada;
}

//  Functie de introducere element in coada
void IntrQ(TQueue coada, char *fct) {
    TCoada elem = (TCoada)malloc(sizeof(TCelula2));
    //  cazul in care alocarea nu reuseste;
    if (!elem) {
        return;
    }
    //  initializarea valorilor
    elem->urm = NULL;
    elem->pre = NULL;
    elem->info = (char*)malloc((strlen(fct) + 1) * sizeof(char));
    strcpy(elem->info, fct);
    //  crearea legaturilor
    if (coada->ultimul == NULL) {
        coada->primul = elem;
        coada->ultimul = elem;
    } else {
        elem->pre = coada->ultimul;
        coada->ultimul->urm = elem;
        coada->ultimul = elem;
    }
}

//  Functie de dezalocare a memoriei din coada
void DistrugeQ(TQueue coada) {
    while (coada->primul != NULL) {
        TCoada next = coada->primul->urm;
        free(coada->primul->info);
        free(coada->primul);
        coada->primul = next;
    }
    free(coada);
}

//  Functie de inversare a ordinii cozii
void SWITCH(TQueue coada) {

    TCoada current = coada->primul;
    TCoada last = coada->ultimul;

    while (current != last && current->pre != last) {
        //  Schimbam legaturile dintre elementul curent si elemntul simetric din coada
        //  (Primul cu ultimul, al doilea cu penultimul, etc.)
        char *temp = current->info;
        current->info = last->info;
        last->info = temp;

        //  mergem cu elementul curent o pozitie in fata si cu ultimul element curent o poz in spate
        current = current->urm;
        last = last->pre;
    }
}

