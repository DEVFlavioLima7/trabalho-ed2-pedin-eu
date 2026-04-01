#include "cadAssinaturas.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h> 

Assinatura* criarNoAssinatura(char cpf_assinante[], int codigo_forma, char data_assinatura[], char data_vencimento[], float valor_assinatura) {
    Assinatura* novo = (Assinatura*)malloc(sizeof(Assinatura));
    if (novo != NULL) {
        strcpy(novo->cpf_assinante, cpf_assinante);
        novo->codigo_forma = codigo_forma;
        strcpy(novo->data_assinatura, data_assinatura);
        strcpy(novo->data_vencimento, data_vencimento);
        novo->valor_assinatura = valor_assinatura;
        novo->esq = NULL;
        novo->dir = NULL;
    }
    return novo;
}

Assinatura* inserirAssinatura(Assinatura* raiz, char cpf_assinante[], int codigo_forma, char data_assinatura[], char data_vencimento[], float valor_assinatura, Assinante* raizAssinantes, FormaAssinatura* listaFormas) {
    // Busca para ver se os requisitos existem
    Assinante* auxA = buscarAssinante(raizAssinantes, cpf_assinante);
    FormaAssinatura* auxF = buscarForma(listaFormas, codigo_forma);

    if (auxA == NULL) {
        printf("\n[Erro] Assinante com CPF %s nao encontrado!\n", cpf_assinante);
    } 
    else if (auxF == NULL) {
        printf("\n[Erro] Forma de Assinatura %d nao encontrada!\n", codigo_forma);
    } 
    else {
        // Se ambos existem, insere na árvore de vendas (assinaturas)
        if (raiz == NULL) {
            raiz = criarNoAssinatura(cpf_assinante, codigo_forma, data_assinatura, data_vencimento, valor_assinatura);
            printf("\nAssinatura realizada com sucesso para: %s\n", auxA->nome);
        } else {
            if (strcmp(cpf_assinante, raiz->cpf_assinante) < 0)
                raiz->esq = inserirAssinatura(raiz->esq, cpf_assinante, codigo_forma, data_assinatura, data_vencimento, valor_assinatura, raizAssinantes, listaFormas);
            else
                raiz->dir = inserirAssinatura(raiz->dir, cpf_assinante, codigo_forma, data_assinatura, data_vencimento, valor_assinatura, raizAssinantes, listaFormas);
        }
    }
    return raiz;
}

void mostrarAssinaturasEfetuadas(Assinatura* raiz) {
    if (raiz != NULL) {
        mostrarAssinaturasEfetuadas(raiz->esq);
        printf("\nCPF Assinante: %s | Plano: %d | Valor: %.2f", 
               raiz->cpf_assinante, raiz->codigo_forma, raiz->valor_assinatura);
        mostrarAssinaturasEfetuadas(raiz->dir);
    }
    
}

// Função auxiliar para achar o sucessor (menor da subárvore direita)
Assinatura* menorNo(Assinatura* no) {
    Assinatura* atual = no;
    while (atual && atual->esq != NULL)
        atual = atual->esq;
    return atual;
}

Assinatura* removerAssinaturaVencida(Assinatura* raiz, char cpf[], char dataAtual[]) {
    if (raiz == NULL) {
        printf("\nAssinatura nao encontrada ou ja removida.\n");
        return raiz;
    }

    // 1. Navega na árvore pelo CPF
    if (strcmp(cpf, raiz->cpf_assinante) < 0) {
        raiz->esq = removerAssinaturaVencida(raiz->esq, cpf, dataAtual);
    } else if (strcmp(cpf, raiz->cpf_assinante) > 0) {
        raiz->dir = removerAssinaturaVencida(raiz->dir, cpf, dataAtual);
    } 
    // 2. Achamos o nó! Agora validamos a data de vencimento
    else {
        // Regra do Item (xiv): Só remove se data_vencimento < dataAtual
        // strcmp funciona bem para datas no formato YYYY/MM/DD. 
        // Se usar DD/MM/AAAA, a comparação de strings pura pode falhar em alguns casos.
        if (strcmp(raiz->data_vencimento, dataAtual) >= 0) {
            printf("\n[Erro] Assinatura do CPF %s ainda esta dentro da validade (Vence em: %s). Nao pode ser removida.\n", 
                   cpf, raiz->data_vencimento);
            return raiz;
        }
        
        // Caso A e B: No com um filho ou nenhum
        if (raiz->esq == NULL) {
            Assinatura* temp = raiz->dir;
            free(raiz);
            printf("\nAssinatura removida com sucesso!\n");
            return temp;
        } else if (raiz->dir == NULL) {
            Assinatura* temp = raiz->esq;
            free(raiz);
            printf("\nAssinatura removida com sucesso!\n");
            return temp;
        }

        // Caso C: Nó com dois filhos (Pega o sucessor em ordem)
        Assinatura* temp = menorNo(raiz->dir);
        // Copia os dados do sucessor para este nó
        strcpy(raiz->cpf_assinante, temp->cpf_assinante);
        raiz->codigo_forma = temp->codigo_forma;
        strcpy(raiz->data_assinatura, temp->data_assinatura);
        strcpy(raiz->data_vencimento, temp->data_vencimento);
        raiz->valor_assinatura = temp->valor_assinatura;

        // Deleta o sucessor
        raiz->dir = removerAssinaturaVencida(raiz->dir, temp->cpf_assinante, dataAtual);
    }
    return raiz;
}
