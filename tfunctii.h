/*Lepadatu Octavian-Stefan 313CB*/
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
//  Structura pentru lista dublu inlantuita
typedef struct celula {
    char info;
    struct celula *pre, *urm;
} TCelula, *TLista;

typedef struct celula2 {
    char *info;
    struct celula2 *pre, *urm;
} TCelula2, *TCoada;

//  Structura pentru tren
typedef struct trenulet {
    TLista lista, mecanic;
}*TTren, TLungime;

//  Structura pentru coada
typedef struct coada {
    TCoada primul, ultimul;
}TMarime,*TQueue;

int IntrL(TLista c);
void MOVE_RIGHT(TLista c, TLista *mecanic);
void MOVE_LEFT(TLista c, TLista *mecanic);
TLista InitL(TLista *mecanic);
void CLEAR_CELL(TLista c, TLista *mecanic);
void CLEAR_ALL(TLista *c, TLista *mecanic);
void WRITE(char x, TLista mecanic);
void SHOW_CURRENT(TLista mecanic, FILE *f);
void SHOW(TTren t, FILE *f);
void INSERT_RIGHT(TLista c, TLista *mecanic, char x);
void INSERT_LEFT(TLista *mecanic, TLista c, char x, FILE *f);
void SEARCH(TLista c, TLista *mecanic, char *x, FILE *f);
void SEARCH_RIGHT(TLista c, TLista *mecanic, char *x, FILE *f);
void SEARCH_LEFT(TLista c, TLista *mecanic, char *x, FILE *f);
TQueue InitQ();
void IntrQ(TQueue coada, char *fct);
void displayQueue(TQueue queue);
void SWITCH(TQueue coada);
void DistrugeQ(TQueue coada);
