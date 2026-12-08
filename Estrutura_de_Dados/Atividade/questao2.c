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
        
        printf("[-] Polinomio %d: ", index);
        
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
        printf("[!] LISTA VAZIA!\n");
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
    int opcao;

    do {
        printf("\n============ POLINOMIOS ============\n[1] Cadastrar Polinomio\n[2] Somar Polinomios\n[3] Multiplicar Polinomios\n[4] Avaliar Polinomio\n[5] Imprimir Polinomio\n[6] Imprimir Lista\n[7] Derivar Polinomio\n[8] Limpar Lista\n[0] Encerrar Sistema\n");
        printf("\n[?] Qual ação deseja realizar: ");
        scanf("%d", &opcao);

        int codigoA, codigoB, novo;
        float x, y, z;
        char variavel;

        switch (opcao) {
            case 1: {
                int quantidade;
                float c;
                int px, py, pz;

                if (polinomios.quantidadePolinomios == MAX_POLINOMIOS) {
                    printf("[!] Limite de polinomios atingido!\n");
                    break;
                }

                printf("[?] Quantidade de termos: ");
                scanf("%d", &quantidade);

                if (quantidade < 0) {
                    printf("[!] Quantidade invalida!\n");
                    break;
                }

                novo = addPolinomio(&polinomios);
                
                for (int i = 0; i < quantidade; i++) {
                    int invalido;
                
                    do {
                        invalido = 0;
                
                        printf("\nTermo %d\n", i + 1);
                
                        printf("[?] Coeficiente: ");
                        scanf("%f", &c);
                
                        printf("[?] Potencia de X: ");
                        scanf("%d", &px);
                
                        printf("[?] Potencia de Y: ");
                        scanf("%d", &py);
                
                        printf("[?] Potencia de Z: ");
                        scanf("%d", &pz);
                
                        if (px < 0 || py < 0 || pz < 0) {
                            printf("[!] Erro: as potencias nao podem ser negativas!\n");
                            invalido = 1;
                        } else if (c == 0) {
                            printf("[!] Erro: o coeficiente nao pode ser zero!\n");
                            invalido = 1;
                        }
                
                        if (!invalido) {
                            Termo *aux = polinomios.polinomios[novo];
                            Termo *ant = NULL;
                            int encontrou = 0;
                
                            if (aux != NULL) {
                                do {
                                    if (aux->potenciaX == px && aux->potenciaY == py && aux->potenciaZ == pz) {
                                        aux->coeficiente += c;
                                        encontrou = 1;
                
                                        printf("[-] Termo semelhante encontrado! Coeficiente atualizado.\n");
                
                                        if (aux->coeficiente == 0) {
                                            if (aux->prox == aux) {
                                                free(aux);
                                                polinomios.polinomios[novo] = NULL;
                                            } else if (aux == polinomios.polinomios[novo]) {
                                                Termo *ult = aux;
                                                while (ult->prox != aux) { ult = ult->prox; }
                
                                                polinomios.polinomios[novo] = aux->prox;
                                                ult->prox = aux->prox;
                                                free(aux);
                                            } else {
                                                ant->prox = aux->prox;
                                                free(aux);
                                            }
                
                                            printf("[-] Os coeficientes se anularam. Termo removido.\n");
                                        }
                
                                        break;
                                    }
                
                                    ant = aux;
                                    aux = aux->prox;
                
                                } while (aux != polinomios.polinomios[novo]);
                            }
                
                            if (!encontrou) {
                                polinomios.polinomios[novo] = addTermo(polinomios.polinomios[novo], c, px, py, pz);
                            }
                        }
                    } while (invalido);
                }

                printf("[-] Polinomio cadastrado! Codigo: %d\n", novo);
                break;
            }
            case 2: {
                if (polinomios.quantidadePolinomios < 1) {
                    printf("[!] Cadastre pelo menos um polinomio!\n");
                    break;
                }

                if (polinomios.quantidadePolinomios == MAX_POLINOMIOS) {
                    printf("[!] Limite de polinomios atingido!\n");
                    break;
                }

                printf("[?] Codigo do primeiro polinomio: ");
                scanf("%d", &codigoA);
                printf("[?] Codigo do segundo polinomio: ");
                scanf("%d", &codigoB);

                if (codigoA < 0 || codigoA >= polinomios.quantidadePolinomios || codigoB < 0 || codigoB >= polinomios.quantidadePolinomios) {
                    printf("[!] Codigo invalido!\n");
                    break;
                }

                novo = addPolinomio(&polinomios);
                polinomios.polinomios[novo] = somaPolinomios(&polinomios, codigoA, codigoB);
                imprimirPolinomio(&polinomios, novo);
                printf("[-] Soma cadastrada! Codigo: %d\n", novo);
                
                break;
            }
            case 3: {
                if (polinomios.quantidadePolinomios < 1) {
                    printf("[!] Cadastre pelo menos um polinomio!\n");
                    break;
                }

                if (polinomios.quantidadePolinomios == MAX_POLINOMIOS) {
                    printf("[!] Limite de polinomios atingido!\n");
                    break;
                }

                printf("[?] Codigo do primeiro polinomio: ");
                scanf("%d", &codigoA);
                printf("[?] Codigo do segundo polinomio: ");
                scanf("%d", &codigoB);

                if (codigoA < 0 || codigoA >= polinomios.quantidadePolinomios || codigoB < 0 || codigoB >= polinomios.quantidadePolinomios) {
                    printf("[!] Codigo invalido!\n");
                    break;
                }

                novo = addPolinomio(&polinomios);
                polinomios.polinomios[novo] = MultiplicacaoPolinomios(&polinomios, codigoA, codigoB);
                imprimirPolinomio(&polinomios, novo);
                printf("[-] Multiplicacao cadastrada! Codigo: %d\n", novo);

                break;
            }
            case 4: {
                if (polinomios.quantidadePolinomios < 1) {
                    printf("[!] Cadastre pelo menos um polinomio!\n");
                    break;
                }

                printf("[!] Codigo do polinomio: ");
                scanf("%d", &codigoA);

                if (codigoA < 0 || codigoA >= polinomios.quantidadePolinomios) {
                    printf("[!] Codigo invalido!\n");
                    break;
                }

                printf("[?] Valor de X: ");
                scanf("%f", &x);
                printf("[?] Valor de Y: ");
                scanf("%f", &y);
                printf("[?] Valor de Z: ");
                scanf("%f", &z);

                printf("[-] Resultado: %g\n", avaliarPolinomio(&polinomios, codigoA, x, y, z));

                break;
            }
            case 5: {
                if (polinomios.quantidadePolinomios < 1) {
                    printf("[!] Cadastre pelo menos um polinomio!\n");
                    break;
                }

                printf("[?] Codigo do polinomio: ");
                scanf("%d", &codigoA);

                if (codigoA < 0 || codigoA >= polinomios.quantidadePolinomios) {
                    printf("[!] Codigo invalido!\n");
                    break;
                }

                imprimirPolinomio(&polinomios, codigoA);

                break;
            }
            case 6:
                imprimirPolinomios(&polinomios);
                break;
            case 7: {
                if (polinomios.quantidadePolinomios < 1) {
                    printf("[!] Cadastre pelo menos um polinomio!\n");
                    break;
                }

                if (polinomios.quantidadePolinomios == MAX_POLINOMIOS) {
                    printf("[!] Limite de polinomios atingido!\n");
                    break;
                }

                printf("[?] Codigo do polinomio: ");
                scanf("%d", &codigoA);

                if (codigoA < 0 || codigoA >= polinomios.quantidadePolinomios) {
                    printf("[!] Codigo invalido!\n");
                    break;
                }

                printf("[?] Variavel para derivar (X, Y ou Z): ");
                scanf(" %c", &variavel);

                if (variavel != 'x' && variavel != 'X' && variavel != 'y' && variavel != 'Y' && variavel != 'z' && variavel != 'Z') {
                    printf("[!] Variavel invalida!\n");
                    break;
                }

                novo = addPolinomio(&polinomios);
                polinomios.polinomios[novo] = derivarPolinomio(&polinomios, codigoA, variavel);
                imprimirPolinomio(&polinomios, novo);
                printf("[-] Derivada cadastrada! Codigo: %d\n", novo);

                break;
            }
            case 8: {
                if (polinomios.quantidadePolinomios == 0) {
                    printf("[-] A lista ja esta vazia!\n");
                    break;
                }
            
                for (int i = 0; i < polinomios.quantidadePolinomios; i++) {
                    Termo *inicio = polinomios.polinomios[i];
            
                    if (inicio != NULL) {
                        Termo *aux = inicio->prox;
            
                        while (aux != inicio) {
                            Termo *prox = aux->prox;
                            free(aux);
                            aux = prox;
                        }
            
                        free(inicio);
                        polinomios.polinomios[i] = NULL;
                    }
                }
                polinomios.quantidadePolinomios = 0;

                printf("[-] Lista limpa com sucesso!\n");
                break;
            }
            case 0:
                printf("[-]  Encerrando programa...\n");
                break;
            default:
                printf("[!] Opcao invalida!\n");
        }
    } while (opcao != 0);

    return 0;
}
