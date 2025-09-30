#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "tfunctii.h"

int main() {
    FILE *f, *g;
    f = fopen("tema1.in", "r");
    g = fopen("tema1.out", "w");
    TTren tren = malloc(sizeof(TLungime));
    tren->lista = InitL(&tren->mecanic);
    TQueue coada = InitQ();
    int n;
    fscanf(f ,"%d", &n);
    fgetc(f);
    int i;
    for(i = 0; i < n; i++) {
        char fct[50];
        fgets(fct, 50, f);
        if(fct[strlen(fct) - 1] == '\n') {
            fct[strlen(fct) - 1] = '\0';
        }
        if(strstr(fct, "SWITCH") != NULL) {
            SWITCH(coada);
        } else if(strstr(fct, "SHOW_CURRENT") != NULL) {
            SHOW_CURRENT(tren->mecanic, g);
        } else if(strstr(fct, "SHOW") != NULL) {
            SHOW(tren, g);
        } else if(strstr(fct, "EXECUTE") != NULL) {
            if(strstr(coada->primul->info, "MOVE_LEFT") != NULL) {
                MOVE_LEFT(tren->lista, &tren->mecanic);
            } else if(strstr(coada->primul->info, "MOVE_RIGHT") != NULL) {
                MOVE_RIGHT(tren->lista, &tren->mecanic);
            } else if(strstr(coada->primul->info, "CLEAR_CELL") != NULL) {
                CLEAR_CELL(tren->lista, &tren->mecanic);
            } else if(strstr(coada->primul->info, "CLEAR_ALL") != NULL) {
                CLEAR_ALL(&tren->lista, &tren->mecanic);
            } else {
                char *p = strtok(coada->primul->info, " ");
                char *arg = strtok(NULL, " ");
                if (strstr(p, "WRITE") != NULL) {
                    WRITE(arg[0], tren->mecanic);
                } else if(strstr(p, "INSERT_RIGHT") != NULL) {
                    INSERT_RIGHT(tren->lista, &tren->mecanic, arg[0]);
                } else if(strstr(p, "INSERT_LEFT") != NULL) {
                    INSERT_LEFT(&tren->mecanic, tren->lista, arg[0], g);
                } else if(strcmp(p, "SEARCH") == 0) {
                    SEARCH(tren->lista, &tren->mecanic, arg, g);
                } else if(strcmp(p, "SEARCH_RIGHT") == 0) {
                    SEARCH_RIGHT(tren->lista, &tren->mecanic, arg, g);
                } else if(strcmp(p, "SEARCH_LEFT") == 0) {
                    SEARCH_LEFT(tren->lista, &tren->mecanic, arg, g);
                }
            }
            TCoada aux = coada->primul;
            coada->primul = coada->primul->urm;
            free(aux->info);
            free(aux);
            if(coada->primul == NULL) {
                free(coada);
                coada = InitQ();
            }
        } else {
            IntrQ(coada, fct);
        }
    }
    CLEAR_ALL(&tren->lista, &tren->mecanic);
    free(tren->mecanic);
    free(tren->lista);
    free(tren);
    DistrugeQ(coada);
    fclose(f);
    fclose(g);
}