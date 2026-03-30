#include "cadAssinaturas.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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