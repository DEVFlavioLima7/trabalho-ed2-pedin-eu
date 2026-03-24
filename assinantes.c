#include "assinantes.h"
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
    Assinante* resultado = NULL;

    if (raiz != NULL) {
        int comparacao = strcmp(cpf, raiz->cpf);
        
        if (comparacao == 0) {
            resultado = raiz;
        } else if (comparacao < 0) {
            resultado = buscarAssinante(raiz->esq, cpf);
        } else {
            resultado = buscarAssinante(raiz->dir, cpf);
        }
    }

    return resultado;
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