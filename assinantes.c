#include "assinantes.h"
#include "cadAssinaturas.h" // ADICIONADO: Essencial para reconhecer buscarAssinaturaPorCPF
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

Assinante* criarNoAssinante(char cpf[], char nome[], char endereco[], char data_nasc[]) {
    Assinante* novo = (Assinante*)malloc(sizeof(Assinante));
    
    if (novo != NULL) {
        strcpy(novo->cpf, cpf);
        strcpy(novo->nome, nome);
        strcpy(novo->endereco, endereco);
        strcpy(novo->data_nascimento, data_nasc);
        novo->esq = NULL;
        novo->dir = NULL;
    }   
    return novo;
}

Assinante* buscarAssinante(Assinante* raiz, char cpf[]) {
    if (raiz == NULL) return NULL;

    int comparacao = strcmp(cpf, raiz->cpf);
    
    if (comparacao == 0) return raiz;
    if (comparacao < 0) return buscarAssinante(raiz->esq, cpf);
    return buscarAssinante(raiz->dir, cpf);
}

Assinante* inserirAssinante(Assinante* raiz, char cpf[], char nome[], char endereco[], char data_nasc[]) {
    if (buscarAssinante(raiz, cpf) != NULL) {
        printf("\nO CPF %s ja esta cadastrado!\n", cpf);
    } else {
        if (raiz == NULL) {
            raiz = criarNoAssinante(cpf, nome, endereco, data_nasc);
        } else {
            if (strcmp(cpf, raiz->cpf) < 0) {
                raiz->esq = inserirAssinante(raiz->esq, cpf, nome, endereco, data_nasc);
            } else {
                raiz->dir = inserirAssinante(raiz->dir, cpf, nome, endereco, data_nasc);
            }
        }
    }
    return raiz;
}

// --- AUXILIAR: Encontra o sucessor (menor da subárvore direita) ---
static Assinante* menorNoAssinante(Assinante* no) {
    Assinante* atual = no;
    while (atual && atual->esq != NULL)
        atual = atual->esq;
    return atual;
}

// --- FUNÇÃO QUE ESTAVA FALTANDO: Remoção real do nó na ABB ---
Assinante* removerNoAssinante(Assinante* raiz, char cpf[]) {
    if (raiz == NULL) return raiz;

    if (strcmp(cpf, raiz->cpf) < 0)
        raiz->esq = removerNoAssinante(raiz->esq, cpf);
    else if (strcmp(cpf, raiz->cpf) > 0)
        raiz->dir = removerNoAssinante(raiz->dir, cpf);
    else {
        // Encontrou o nó a ser removido
        if (raiz->esq == NULL) {
            Assinante* temp = raiz->dir;
            free(raiz);
            printf("\n[Sucesso] Assinante removido do sistema.\n");
            return temp;
        } else if (raiz->dir == NULL) {
            Assinante* temp = raiz->esq;
            free(raiz);
            printf("\n[Sucesso] Assinante removido do sistema.\n");
            return temp;
        }

        // Caso com dois filhos: Sucessor em ordem
        Assinante* temp = menorNoAssinante(raiz->dir);
        strcpy(raiz->cpf, temp->cpf);
        strcpy(raiz->nome, temp->nome);
        strcpy(raiz->endereco, temp->endereco);
        strcpy(raiz->data_nascimento, temp->data_nascimento);
        
        raiz->dir = removerNoAssinante(raiz->dir, temp->cpf);
    }
    return raiz;
}

// --- ITEM xv: Remoção com trava de segurança ---
Assinante* removerAssinanteComTrava(Assinante* raizAssinantes, Assinatura* raizVendas, char cpf[]) {
    // Agora o compilador reconhece buscarAssinaturaPorCPF devido ao include
    if (buscarAssinaturaPorCPF(raizVendas, cpf) != NULL) {
        printf("\n[Erro] Nao e possivel remover: O assinante %s possui uma assinatura ATIVA!\n", cpf);
        return raizAssinantes;
    }

    return removerNoAssinante(raizAssinantes, cpf); 
}

void mostrarAssinantes(Assinante* raiz) {
    if (raiz != NULL) {
        mostrarAssinantes(raiz->esq);
        printf("---------------------------\n");
        printf("CPF: %s\n", raiz->cpf);
        printf("Nome: %s\n", raiz->nome);
        printf("Endereco: %s\n", raiz->endereco);
        printf("Nascimento: %s\n", raiz->data_nascimento);
        mostrarAssinantes(raiz->dir);
    }
}

void liberarAssinantesABB(Assinante* raiz) {
    if (raiz != NULL) {
        liberarAssinantesABB(raiz->esq);
        liberarAssinantesABB(raiz->dir);
        free(raiz);
    }
}