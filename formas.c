#include "formas.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

FormaAssinatura* criarNoForma(int codigo_forma, int num_livros_mensais, int num_generos_mensais, char generos_escolhidos[], char tipo_encarnacao[], float valor_mensal, float valor_anual){

    FormaAssinatura* novo = (FormaAssinatura*)malloc(sizeof(FormaAssinatura));
    
    if (novo != NULL) {
        novo->codigo_forma = codigo_forma;
        novo->num_livros_mensais = num_livros_mensais;
        novo->num_generos_mensais = num_generos_mensais;
        strcpy(novo->generos_escolhidos, generos_escolhidos);
        strcpy(novo->tipo_encarnacao, tipo_encarnacao);
        novo->valor_mensal = valor_mensal;
        novo->valor_anual = valor_anual;
        novo->prox = NULL;
    }
    return novo;
}

FormaAssinatura* buscarForma(FormaAssinatura* inicio, int codigo_forma) {
    FormaAssinatura* aux = inicio;
    FormaAssinatura* resultado = NULL;

    while (aux != NULL && resultado == NULL) {
        if (aux->codigo_forma == codigo_forma) {
            resultado = aux;
        }
        aux = aux->prox;
    }
    return resultado;
}

FormaAssinatura* inserirForma(FormaAssinatura* inicio, int codigo_forma, int num_livros_mensais, int num_generos_mensais, char generos_escolhidos[], char tipo_encarnacao[], float valor_mensal, float valor_anual) {
    if (buscarForma(inicio, codigo_forma) != NULL) {
        printf("\nCodigo %d ja existe na lista de formas.\n", codigo_forma);
    } else {
        FormaAssinatura* novo = criarNoForma(codigo_forma, num_livros_mensais, num_generos_mensais, generos_escolhidos, tipo_encarnacao, valor_mensal, valor_anual);
        if (inicio == NULL) {
            inicio = novo;
        } else {
            FormaAssinatura* aux = inicio;
            while (aux->prox != NULL) {
                aux = aux->prox;
            }
            aux->prox = novo;
        }
        printf("\nForma de Assinatura cadastrada!\n");
    }
    return inicio;
}

void mostrarFormas(FormaAssinatura* inicio) {
    FormaAssinatura* aux = inicio;
    if (aux == NULL) {
        printf("\nNenhuma forma cadastrada.\n");
    } else {
        printf("\n--- LISTA DE FORMAS ---");
        while (aux != NULL) {
            printf("\nID: %d | Livros: %d | R$ %.2f", aux->codigo_forma, aux->num_livros_mensais, aux->valor_mensal);
            aux = aux->prox;
        }
    }
}

void liberarFormas(FormaAssinatura* lista) {
    FormaAssinatura* atual = lista;
    while (atual != NULL) {
        FormaAssinatura* temp = atual;
        atual = atual->prox;
        free(temp); // Libera o nó atual da lista encadeada
    }
}