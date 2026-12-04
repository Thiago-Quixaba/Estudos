#include <stdio.h>
#include <stdlib.h>

#define MAX_POLINOMIOS 10

typedef struct termo {
    int coeficiente;
    int potenciaX;
    int potenciaY;
    int potenciaZ;
    
    struct termo *prox;
} Termo;

typedef struct listaPolinomios {
    Termo *polinomios[MAX_POLINOMIOS];
    int quantidadePolinomios;
} ListaPolinomios;

Termo* addTermo(Termo* init, int c, int x, int y, int z) {
    Termo *novo = (Termo*) calloc(1, sizeof(Termo));
    
    novo->coeficiente = c;
    novo->potenciaX = x;
    novo->potenciaY = y;
    novo->potenciaZ = z;
    
    if (init == NULL) {
        novo->prox = novo;
        
        return novo;
    } else {
        Termo *ult = init;
        while (ult->prox != init) {
            ult = ult->prox;
        }
        
        novo->prox = init;
        ult->prox = novo;
        
        return init;
    }
}

int addPolinomio(ListaPolinomios *lista) {
    if (lista->quantidadePolinomios >= MAX_POLINOMIOS) {
        return -1;
    }

    lista->polinomios[lista->quantidadePolinomios] = NULL;
    lista->quantidadePolinomios++;

    return lista->quantidadePolinomios - 1;
}

Termo* somaPolinomio(ListaPolinomios* lista, int indexA, int indexB) {
    if (lista->polinomios[indexA] == NULL && lista->polinomios[indexB] == NULL) {
        return NULL;
    } else if (lista->polinomios[indexA] == NULL) {
        Termo* novo = NULL;
        Termo* init = lista->polinomios[indexB];
        Termo* aux = lista->polinomios[indexB];
        
        do {
            novo = addTermo(novo, aux->coeficiente, aux->potenciaX, aux->potenciaY, aux->potenciaZ);
            aux = aux->prox;
        } while (init != aux);
        
        return novo;
    } else if (lista->polinomios[indexB] == NULL) {
        Termo* novo = NULL;
        Termo* init = lista->polinomios[indexA];
        Termo* aux = lista->polinomios[indexA];
        
        do {
            novo = addTermo(novo, aux->coeficiente, aux->potenciaX, aux->potenciaY, aux->potenciaZ);
            aux = aux->prox;
        } while (init != aux);
        
        return novo;
    }
    
    Termo* novo = NULL;
    Termo* initA = lista->polinomios[indexA];
    Termo* auxA = lista->polinomios[indexA];

    do {
        Termo* initB = lista->polinomios[indexB];
        Termo* auxB = lista->polinomios[indexB];
        
        novo = addTermo(novo, auxA->coeficiente, auxA->potenciaX, auxA->potenciaY, auxA->potenciaZ);
        do {
            if (auxA->potenciaX == auxB->potenciaX && auxA->potenciaY == auxB->potenciaY && auxA->potenciaZ == auxB->potenciaZ) {
                if (auxA->coeficiente + auxB->coeficiente == 0) {
                    if (novo->prox == novo) {
                        free(novo);
                        novo = NULL;
                    } else {
                        Termo *ant = novo;
                
                        while (ant->prox->prox != novo) {
                            ant = ant->prox;
                        }
                
                        free(ant->prox);
                        ant->prox = novo;
                    }
                } else {
                    novo->coeficiente += auxB->coeficiente;
                }
            }

            auxB = auxB->prox;
        } while (initB != auxB);

        auxA = auxA->prox;
    } while (initA != auxA);
    
    Termo* initB = lista->polinomios[indexB];
    Termo* auxB = lista->polinomios[indexB];

    do {
        Termo* auxA = initA;
        int encontrou = 0;

        do {
            if (auxB->potenciaX == auxA->potenciaX && auxB->potenciaY == auxA->potenciaY && auxB->potenciaZ == auxA->potenciaZ) {
                encontrou = 1;
                break;
            }

            auxA = auxA->prox;
        } while (auxA != initA);

        if (!encontrou) {
            novo = addTermo(novo, auxB->coeficiente, auxB->potenciaX, auxB->potenciaY, auxB->potenciaZ);
        }

        auxB = auxB->prox;
    } while (auxB != initB);
    
    return novo;
}

int main() {
    ListaPolinomios polinomios = {0};
}
