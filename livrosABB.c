#include "livrosABB.h"

// Inserção simples: menor à esquerda, maior à direita
LivroABB* inserirLivroABB(LivroABB* raiz, char isbn[], char titulo[], char autor[]) {
    if (raiz == NULL) {
        LivroABB* novo = (LivroABB*)malloc(sizeof(LivroABB));
        strcpy(novo->ISBN, isbn);
        strcpy(novo->titulo, titulo);
        strcpy(novo->autor, autor);
        novo->esq = novo->dir = NULL;
        return novo;
    }

    if (strcmp(isbn, raiz->ISBN) < 0)
        raiz->esq = inserirLivroABB(raiz->esq, isbn, titulo, autor);
    else if (strcmp(isbn, raiz->ISBN) > 0)
        raiz->dir = inserirLivroABB(raiz->dir, isbn, titulo, autor);

    return raiz;
}

// Busca simples: Onde mediremos o tempo de performance
LivroABB* buscarLivroABB(LivroABB* raiz, char isbn[]) {
    if (raiz == NULL || strcmp(isbn, raiz->ISBN) == 0)
        return raiz;
    
    if (strcmp(isbn, raiz->ISBN) < 0)
        return buscarLivroABB(raiz->esq, isbn);
    
    return buscarLivroABB(raiz->dir, isbn);
}

// Liberação de memória (Pós-ordem)
void liberarABB(LivroABB* raiz) {
    if (raiz != NULL) {
        liberarABB(raiz->esq);
        liberarABB(raiz->dir);
        free(raiz);
    }
}