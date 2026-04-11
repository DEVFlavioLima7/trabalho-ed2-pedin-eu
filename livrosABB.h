#ifndef LIVROS_ABB_H
#define LIVROS_ABB_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Estrutura de Árvore Binária de Busca comum (ABB)
typedef struct livroABB {
    char ISBN[20];
    char titulo[100];
    char autor[50];
    struct livroABB *esq;
    struct livroABB *dir;
} LivroABB;

// Protótipos para o Exercício 3
LivroABB* inserirLivroABB(LivroABB* raiz, char isbn[], char titulo[], char autor[]);
LivroABB* buscarLivroABB(LivroABB* raiz, char isbn[]);
void liberarABB(LivroABB* raiz);

#endif