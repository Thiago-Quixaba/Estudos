// dessa vez eu vou usar comentarios porquê a questão é complexa e eu não quero me perder

#include <stdio.h>
#include <stdlib.h>

#define LIMITE_MEMORIA 1024 // A senhora não especificou o limite de memoria, então eu arbitrariamente escolhi 1024 Killobytes 

typedef struct no {
    int estado; // 0 é livre, 1 é ocupado
    int inicioBloco;
    int fimBloco;

    struct no *proximo;
    struct no *anterior;
} No;

No* procurarUltimoNo(No *inicio) {
    if (inicio->proximo == NULL) {
        return inicio;
    } else {
        return(procurarUltimoNo(inicio->proximo));
    }
}

No* addNo(No *inicio, int estado, int inicioBloco, int fimBloco) {
    No *novoNo = calloc(1, sizeof(No));

    novoNo->estado = estado; // 0 é livre, 1 é ocupado
    novoNo->inicioBloco = inicioBloco;
    novoNo->fimBloco = fimBloco;
    novoNo->proximo = NULL;
    
    if (inicio == NULL) {
        novoNo->anterior = NULL;
        return novoNo;
    } else {
        No *fim = procurarUltimoNo(inicio);
        novoNo->anterior = fim;
        fim->proximo = novoNo;
        return inicio;
    }
}

void exibirBlocos(No *no, int i) {
    if(no->estado) {
        printf("[[%d] OCUPADO: %d - %d] ", i,  no->inicioBloco, no->fimBloco);
    } else {
        printf("[[%d] LIVRE: %d - %d] ", i,  no->inicioBloco, no->fimBloco);
    }

    if (no->proximo != NULL) {
        exibirBlocos(no->proximo, ++i);
    }
}

No* inverterEstadoBloco(No *no, No *inicio) {
    if (no->anterior != NULL && no->proximo != NULL){
        no->anterior->fimBloco = no->proximo->fimBloco;
        if (no->proximo->proximo != NULL) {
            no->anterior->proximo = no->proximo->proximo;
            no->proximo->proximo->anterior = no->anterior;
        } else {
            no->anterior->proximo = NULL;
        }
        free(no->proximo);
    } else if (no->anterior != NULL) {
        no->anterior->fimBloco = no->fimBloco;
        no->anterior->proximo = NULL;
    } else if (no->proximo != NULL) {
        no->proximo->inicioBloco = no->inicioBloco;
        no->proximo->anterior = NULL;
        inicio = no->proximo;
    } else {
        no->estado = !no->estado;

        return no;
    }

    free(no);
    return inicio;
}

No* inverterEstadoIntervalo(int inicioBloco, int fimBloco, No *inicio) {
    No* atual = inicio;
    while (inicioBloco > atual->fimBloco ) {
        if (atual->proximo != NULL) {
            atual = atual->proximo;
        } else {
            printf("3RR0 1N35P3R4D01");
            return NULL; // é pra dar erro mesmo, comportamento não esperado, mas previsto
        }
    }
    if (fimBloco > atual->fimBloco) {
        printf("3RR0 1N35P3R4D01");
        return NULL; // é pra dar erro mesmo, comportamento não esperado, mas previsto
    }
    
    if (inicioBloco == atual->inicioBloco) {
        if (fimBloco < atual->fimBloco) {
            if (atual->anterior != NULL) {
                atual->inicioBloco = fimBloco + 1;
                atual->anterior->fimBloco = fimBloco;
            } else {
                No *novoNo = calloc(1, sizeof(No));

                novoNo->estado = !atual->estado; 
                novoNo->inicioBloco = inicioBloco;
                novoNo->fimBloco = fimBloco;
                novoNo->anterior = NULL;
                novoNo->proximo = atual;

                atual->inicioBloco = fimBloco + 1;
                atual->anterior = novoNo;

                inicio = novoNo;
            }
        } else {
            inicio = inverterEstadoBloco(atual, inicio);
        }
    } else if (fimBloco == atual->fimBloco) {

        if (atual->proximo != NULL) {
            atual->fimBloco = inicioBloco - 1;
            atual->proximo->inicioBloco = inicioBloco;
        } else {
            No *novoNo = calloc(1, sizeof(No));

            novoNo->estado = !atual->estado; 
            novoNo->inicioBloco = inicioBloco;
            novoNo->fimBloco = fimBloco;
            novoNo->anterior = atual;
            novoNo->proximo = NULL;

            atual->fimBloco = inicioBloco - 1;
            atual->proximo = novoNo;
        }
    } else {
        int aux = atual->fimBloco;
        atual->fimBloco = inicioBloco - 1;

        No *novoNo1 = calloc(1, sizeof(No));

        novoNo1->estado = !atual->estado; 
        novoNo1->inicioBloco = inicioBloco;
        novoNo1->fimBloco = fimBloco;
        novoNo1->anterior = atual;

        No *novoNo2 = calloc(1, sizeof(No));

        novoNo2->estado = atual->estado; 
        novoNo2->inicioBloco = fimBloco + 1;
        novoNo2->fimBloco = aux;
        novoNo2->anterior = novoNo1;

        novoNo2->proximo = atual->proximo;
        novoNo1->proximo = novoNo2;
        atual->proximo = novoNo1;

        if (novoNo2->proximo != NULL) {
            novoNo2->proximo->anterior = novoNo2;
        }
    }

    return inicio;
}

No* procurarNo(No* atual, int i) {
    if (i == 0) {
        return atual;
    } else if (atual->proximo != NULL) {
        return procurarNo(atual->proximo, --i);
    } else {
        printf("3RR0 1N35P3R4D0!");
        return NULL;
    }
}

int main() {
    No *inicio = NULL;

    int tempInicio = 0, tempFim, tempEstado;
    char tempEstadoChar;
    
    printf("Informe o fim desse bloco de memoria [%d - %d]: ", tempInicio, LIMITE_MEMORIA - 1);
    scanf("%d", &tempFim);
    if (tempFim >= LIMITE_MEMORIA || tempFim < tempInicio) {
        printf("3RR0 1N35P3R4D0!");
        return 1;
    }
    printf("Informe o estado [O - Ocupado | L - Livre]: ");
    scanf(" %c", &tempEstadoChar);

    switch (tempEstadoChar) {
        case 'o':
        case 'O':
            tempEstado = 1;
            break;
        case 'l':
        case 'L':
            tempEstado = 0;
            break;        
        default:
            printf("3RR0 1N35P3R4D0!");
            return 1;
    }

    inicio = addNo(inicio, tempEstado, tempInicio, tempFim);

    while (tempFim < LIMITE_MEMORIA - 1) {
        tempEstado = !tempEstado;
        tempInicio = tempFim + 1;

        printf("Informe o fim desse bloco de memoria [%d - %d]: ", tempInicio, LIMITE_MEMORIA - 1);
        scanf("%d", &tempFim);
        if (tempFim >= LIMITE_MEMORIA || tempFim < tempInicio) {
            printf("3RR0 1N35P3R4D0!");
            return 1;
        }

        inicio = addNo(inicio, tempEstado, tempInicio, tempFim);
    }

    int escolha;
    do {
        printf("O que deseja fazer? \n[1] - Visualizar blocos de mémoria.\n[2] - Inverter estado de um bloco de memória.\n[3] - Inverter estado de memória em um intervalo.\n[0] - Encerrar programa.\n");
        scanf("%d", &escolha);

        No* temp;

        switch (escolha){
            case 1:
                printf("\n");
                exibirBlocos(inicio, 0);
                printf("\n\n");
                break;
            case 2:
                printf("Informe qual bloco de memria deseja inverter: ");
                int bloco;
                scanf("%d", &bloco);
                temp = procurarNo(inicio, bloco);
                if (temp != NULL) {
                    inicio = inverterEstadoBloco(temp, inicio);
                } else {
                    return 1;
                }
                break;
            case 3:
                printf("Informe qual intervalo de memória deseja inverter o estado: ");
                scanf("%d %d", &tempInicio, &tempFim);
                if (tempInicio > tempFim || tempInicio < 0 || tempFim >= LIMITE_MEMORIA) {
                    printf("3RR0 1N35P3R4D0!");
                    return 1;
                }
                inicio = inverterEstadoIntervalo(tempInicio, tempFim, inicio);
                if (inicio == NULL) {
                    return 1;
                }
                break;
            case 0:
                break;
            default:
                printf("Ação Invalida!\n");
                break;
        }
    } while (escolha != 0);

    return 0;
}