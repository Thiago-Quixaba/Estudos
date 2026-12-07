#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POLINOMIOS 10

typedef struct termo {
    float coeficiente;
    int potenciaX;
    int potenciaY;
    int potenciaZ;
    
    struct termo *prox;
} Termo;

typedef struct listaPolinomios {
    Termo *polinomios[MAX_POLINOMIOS];
    int quantidadePolinomios;
} ListaPolinomios;

Termo* addTermo(Termo* init, float c, int x, int y, int z) {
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

Termo* somaPolinomios(ListaPolinomios* lista, int indexA, int indexB) {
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
    Termo* inicio = NULL;
    Termo* initA = lista->polinomios[indexA];
    Termo* auxA = lista->polinomios[indexA];

    do {
        Termo* initB = lista->polinomios[indexB];
        Termo* auxB = lista->polinomios[indexB];
        
        inicio = addTermo(inicio, auxA->coeficiente, auxA->potenciaX, auxA->potenciaY, auxA->potenciaZ);
        novo = inicio;
        while (novo->prox != inicio) { novo = novo->prox; }
        
        do {
            if (auxA->potenciaX == auxB->potenciaX && auxA->potenciaY == auxB->potenciaY && auxA->potenciaZ == auxB->potenciaZ) {
               if (auxA->coeficiente + auxB->coeficiente == 0) {
                    if (novo == inicio) {
                        free(novo);
                        novo = NULL;
                        inicio = NULL;
                    } else {
                        Termo *ant = inicio;
                
                        while (ant->prox != novo) {
                            ant = ant->prox;
                        }
                
                        ant->prox = inicio;
                        free(novo);
                        novo = ant;
                    }
                } else {
                    novo->coeficiente += auxB->coeficiente;
                }
                
                break;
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
            inicio = addTermo(inicio, auxB->coeficiente, auxB->potenciaX, auxB->potenciaY, auxB->potenciaZ);
        }

        auxB = auxB->prox;
    } while (auxB != initB);
    
    return inicio;
}

Termo* MultiplicacaoPolinomios(ListaPolinomios* lista, int indexA, int indexB) {
    if (lista->polinomios[indexA] == NULL || lista->polinomios[indexB] == NULL) {
        return NULL;
    }
    
    Termo *inicio = NULL;
    Termo *initA = lista->polinomios[indexA];
    Termo *initB = lista->polinomios[indexB];
    
    Termo *auxA = initA;
    
    do {
        Termo *auxB = initB;
        do {
            float c = auxA->coeficiente * auxB->coeficiente;
            int x = auxA->potenciaX + auxB->potenciaX;
            int y = auxA->potenciaY + auxB->potenciaY;
            int z = auxA->potenciaZ + auxB->potenciaZ;
            int encontrou = 0;
            
            if (inicio != NULL) {
                Termo *aux = inicio;
                Termo *ant = NULL;
            
                do {
                    if (aux->potenciaX == x &&
                        aux->potenciaY == y &&
                        aux->potenciaZ == z) {
            
                        encontrou = 1;
                        aux->coeficiente += c;
            
                        if (aux->coeficiente == 0) {
                            if (aux == inicio) {
                                if (aux->prox == inicio) {
                                    free(aux);
                                    inicio = NULL;
                                } else {
                                    Termo *ult = inicio;
            
                                    while (ult->prox != inicio) {
                                        ult = ult->prox;
                                    }
            
                                    inicio = aux->prox;
                                    ult->prox = inicio;
                                    free(aux);
                                }
                            } else {
                                ant->prox = aux->prox;
                                free(aux);
                            }
                        }
            
                        break;
                    }
            
                    ant = aux;
                    aux = aux->prox;
            
                } while (aux != inicio);
            }
            
            if (!encontrou && c != 0) {
                inicio = addTermo(inicio, c, x, y, z);
            }
            
            auxB = auxB->prox;
        } while (auxB != initB);
        
        auxA = auxA->prox;
    } while (auxA != initA);
    
    return inicio;
}

float avaliarPolinomio(ListaPolinomios* lista, int index, float x, float y, float z) {
    if (lista->polinomios[index] == NULL) {
        return 0;
    }
    
    Termo *inicio = lista->polinomios[index];
    Termo *aux = inicio;
    float soma = 0;
    
    do {
        soma += aux->coeficiente * pow(x, aux->potenciaX) * pow(y, aux->potenciaY) * pow(z, aux->potenciaZ);
        
        aux = aux->prox;
    } while (aux != inicio);
    
    return soma;
}

void imprimirPolinomio(ListaPolinomios* lista, int index) {
    if (lista->polinomios[index] == NULL) {
        printf("0\n");
    } else {
        
        Termo *inicio = lista->polinomios[index];
        Termo *aux = inicio;
        
        printf("Polinomio %d: ", index);
        
        do {
            printf("%g", aux->coeficiente);
            
            if (aux->potenciaX != 0) {
                printf(".X");
                if (aux->potenciaX != 1) {
                    printf("^%d", aux->potenciaX);
                }
            }
            if (aux->potenciaY != 0) {
                printf(".Y");
                if (aux->potenciaY != 1) {
                    printf("^%d", aux->potenciaY);
                }
            }
            if (aux->potenciaZ != 0) {
                printf(".Z");
                if (aux->potenciaZ != 1) {
                    printf("^%d", aux->potenciaZ);
                }
            }
            if (aux->prox != inicio) {
                if (aux->prox->coeficiente > 0) {
                    printf("+");
                }
            } else {
                printf("\n");
            }
            
            aux = aux->prox;
        } while (aux != inicio);
    }
}

void imprimirPolinomios(ListaPolinomios* lista) {
    if (lista == NULL || lista->quantidadePolinomios == 0) {
        printf("LISTA VAZIA!\n");
    } else {
        for (int i = 0; i < lista->quantidadePolinomios; i++) {
            imprimirPolinomio(lista, i);
        }
    }
}

Termo* derivarPolinomio(ListaPolinomios* lista, int index, char variavel) {
    if (lista->polinomios[index] == NULL) {
        return NULL;
    }
    
    Termo *inicio = lista->polinomios[index];
    Termo *aux = inicio;
    
    Termo *novo = NULL;
    do {
        switch (variavel) {
            case 'x':
            case 'X':
                if (aux->potenciaX != 0) {
                    novo = addTermo(novo, aux->coeficiente * aux->potenciaX, aux->potenciaX - 1, aux->potenciaY, aux->potenciaZ);
                }
                break;
            case 'y':
            case 'Y':
                if (aux->potenciaY != 0) {
                    novo = addTermo(novo, aux->coeficiente * aux->potenciaY, aux->potenciaX, aux->potenciaY - 1, aux->potenciaZ);
                }
                break;
            case 'z':
            case 'Z':
                if (aux->potenciaZ != 0) {
                    novo = addTermo(novo, aux->coeficiente * aux->potenciaZ, aux->potenciaX, aux->potenciaY, aux->potenciaZ - 1);
                }
                break;
            default:
                return NULL;
        }
        
        aux = aux->prox;
    } while (aux != inicio);
    
    return novo;
}

int main() {
    ListaPolinomios polinomios = {0};
}
