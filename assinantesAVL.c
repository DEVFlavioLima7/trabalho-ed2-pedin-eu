#include "assinantesAVL.h"
#include "assinaturasAVL.h" // Necessário para a busca da trava
#include "avl_utils.h"      // Onde reside a lógica de balanceamento modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


Assinante* inserirAssinanteAVL(Assinante* no, char cpf[], char nome[], char end[], char nasc[]) {

    if (no == NULL) {
        Assinante* novo = (Assinante*)malloc(sizeof(Assinante));
        if (novo == NULL) return NULL;
        strcpy(novo->cpf, cpf); 
        strcpy(novo->nome, nome);
        strcpy(novo->endereco, end); 
        strcpy(novo->data_nascimento, nasc);
        novo->altura = 1; 
        novo->esq = novo->dir = NULL;
        return novo;
    }

    if (strcmp(cpf, no->cpf) < 0) 
        no->esq = inserirAssinanteAVL(no->esq, cpf, nome, end, nasc);
    else if (strcmp(cpf, no->cpf) > 0) 
        no->dir = inserirAssinanteAVL(no->dir, cpf, nome, end, nasc);
    else 
        return no; 

    no->altura = 1 + maximo(alturaAssinante(no->esq), alturaAssinante(no->dir));

    balancearAssinante(&no);

    return no;
}

static Assinante* noComValorMinimo(Assinante* no) {
    Assinante* atual = no;
    while (atual->esq != NULL) atual = atual->esq;
    return atual;
}



Assinante* removerNoAssinanteAVL(Assinante* raiz, char cpf[]) {
    if (raiz == NULL) return raiz;

    if (strcmp(cpf, raiz->cpf) < 0)
        raiz->esq = removerNoAssinanteAVL(raiz->esq, cpf);
    else if (strcmp(cpf, raiz->cpf) > 0)
        raiz->dir = removerNoAssinanteAVL(raiz->dir, cpf);
    else {
        // Encontrou o nó
        if ((raiz->esq == NULL) || (raiz->dir == NULL)) {
            Assinante* temp = raiz->esq ? raiz->esq : raiz->dir;
            if (temp == NULL) {
                temp = raiz;
                raiz = NULL;
            } else {
                *raiz = *temp; // Copia dados do filho único
            }
            free(temp);
            printf("\n[Sucesso] Assinante removido do sistema.\n");
        } else {
            // Nó com dois filhos: Sucessor (mínimo da direita)
            Assinante* temp = noComValorMinimo(raiz->dir);
            strcpy(raiz->cpf, temp->cpf);
            strcpy(raiz->nome, temp->nome);
            raiz->dir = removerNoAssinanteAVL(raiz->dir, temp->cpf);
        }
    }

    if (raiz == NULL) return raiz;

    // Atualiza altura
    raiz->altura = 1 + maximo(alturaAssinante(raiz->esq), alturaAssinante(raiz->dir));

    // REBALANCEAMENTO MODULAR (Mesma função usada no inserir)
    balancearAssinante(&raiz);

    return raiz;
}

/**
 * ITEM xv: REMOVER ASSINANTE COM TRAVA (Regra de Negócio)
 */
Assinante* removerAssinanteComTravaAVL(Assinante* raizA, Assinatura* raizV, char cpf[]) {
    if (buscarAssinaturaPorCPFAVL(raizV, cpf) != NULL) {
        printf("\n[Erro AVL] Remocao negada: Assinante %s tem planos ativos!\n", cpf);
        return raizA;
    }
    return removerNoAssinanteAVL(raizA, cpf);
}

/**
 * RELATÓRIO: Mostrar Assinantes (Em-Ordem)
 */
void mostrarAssinantesAVL(Assinante* raiz) {
    if (raiz != NULL) {
        mostrarAssinantesAVL(raiz->esq);
        printf("CPF: %s | Nome: %s\n", raiz->cpf, raiz->nome);
        mostrarAssinantesAVL(raiz->dir);
    }
}


/**
 * DESALOCAÇÃO: Libera memória da árvore
 */
void liberarAssinantesAVL(Assinante* raiz) {
    if (raiz != NULL) {
        liberarAssinantesAVL(raiz->esq);
        liberarAssinantesAVL(raiz->dir);
        free(raiz);
    }
}