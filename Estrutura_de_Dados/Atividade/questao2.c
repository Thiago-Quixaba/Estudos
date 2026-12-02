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
    if (lista->polinomios[indexA] == NULL || lista->polinomios[indexB] == NULL) {
        return NULL;
    }
    
    Termo* novo = calloc(1, sizeof(Termo));
    Termo* initA = lista->polinomios[indexA];
    Termo* auxA = lista->polinomios[indexA];

    do {
        Termo* initB = lista->polinomios[indexB];
        Termo* auxB = lista->polinomios[indexB];

        do {
            if (auxA->potenciaX == auxB->potenciaX && auxA->potenciaY == auxB->potenciaY && auxA->potenciaZ == auxB->potenciaZ) {
                novo = addTermo(novo, auxA->coeficiente + auxB->coeficiente, auxA->potenciaX, auxA->potenciaY, auxA->potenciaZ);
            }

            auxB = auxB->prox;
        } while (initB != auxB);

        auxA = auxA->prox;
    } while (initA != auxA);
    

}

int main() {
    ListaPolinomios polinomios = {0};
}