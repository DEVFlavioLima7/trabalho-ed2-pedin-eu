#include "avl_utils.h"
#include <stdio.h>
#include <stdlib.h>

// Função básica de comparação
int maximo(int a, int b) {
    return (a > b) ? a : b;
}

// =================================================================
// SECTION: LÓGICA PARA LIVROS
// =================================================================

int alturaLivro(Livro* n) { return (n == NULL) ? 0 : n->altura; }

int FB_Livro(Livro* n) { 
    return (n == NULL) ? 0 : alturaLivro(n->esq) - alturaLivro(n->dir); 
}

static Livro* rotDirLivro(Livro* y) {
    Livro* x = y->esq;
    Livro* T2 = x->dir;
    x->dir = y; y->esq = T2;
    y->altura = maximo(alturaLivro(y->esq), alturaLivro(y->dir)) + 1;
    x->altura = maximo(alturaLivro(x->esq), alturaLivro(x->dir)) + 1;
    return x;
}

static Livro* rotEsqLivro(Livro* x) {
    Livro* y = x->dir;
    Livro* T2 = y->esq;
    y->esq = x; x->dir = T2;
    x->altura = maximo(alturaLivro(x->esq), alturaLivro(x->dir)) + 1;
    y->altura = maximo(alturaLivro(y->esq), alturaLivro(y->dir)) + 1;
    return y;
}

void balancearLivro(Livro **R) {
    int fb = FB_Livro(*R);
    if (fb == 2) {
        if (FB_Livro((*R)->esq) < 0) (*R)->esq = rotEsqLivro((*R)->esq);
        *R = rotDirLivro(*R);
    } else if (fb == -2) {
        if (FB_Livro((*R)->dir) > 0) (*R)->dir = rotDirLivro((*R)->dir);
        *R = rotEsqLivro(*R);
    }
}

// =================================================================
// SECTION: LÓGICA PARA ASSINANTES
// =================================================================

int alturaAssinante(Assinante* n) { return (n == NULL) ? 0 : n->altura; }

int FB_Assinante(Assinante* n) {
    return (n == NULL) ? 0 : alturaAssinante(n->esq) - alturaAssinante(n->dir);
}

static Assinante* rotDirAssinante(Assinante* y) {
    Assinante* x = y->esq;
    Assinante* T2 = x->dir;
    x->dir = y; y->esq = T2;
    y->altura = maximo(alturaAssinante(y->esq), alturaAssinante(y->dir)) + 1;
    x->altura = maximo(alturaAssinante(x->esq), alturaAssinante(x->dir)) + 1;
    return x;
}

static Assinante* rotEsqAssinante(Assinante* x) {
    Assinante* y = x->dir;
    Assinante* T2 = y->esq;
    y->esq = x; x->dir = T2;
    x->altura = maximo(alturaAssinante(x->esq), alturaAssinante(x->dir)) + 1;
    y->altura = maximo(alturaAssinante(y->esq), alturaAssinante(y->dir)) + 1;
    return y;
}

void balancearAssinante(Assinante **R) {
    int fb = FB_Assinante(*R);
    if (fb == 2) {
        if (FB_Assinante((*R)->esq) < 0) (*R)->esq = rotEsqAssinante((*R)->esq);
        *R = rotDirAssinante(*R);
    } else if (fb == -2) {
        if (FB_Assinante((*R)->dir) > 0) (*R)->dir = rotDirAssinante((*R)->dir);
        *R = rotEsqAssinante(*R);
    }
}

// =================================================================
// SECTION: LÓGICA PARA ASSINATURAS (VENDAS)
// =================================================================

int alturaAssinatura(Assinatura* n) { return (n == NULL) ? 0 : n->altura; }

int FB_Assinatura(Assinatura* n) {
    return (n == NULL) ? 0 : alturaAssinatura(n->esq) - alturaAssinatura(n->dir);
}

static Assinatura* rotDirAssinatura(Assinatura* y) {
    Assinatura* x = y->esq;
    Assinatura* T2 = x->dir;
    x->dir = y; y->esq = T2;
    y->altura = maximo(alturaAssinatura(y->esq), alturaAssinatura(y->dir)) + 1;
    x->altura = maximo(alturaAssinatura(x->esq), alturaAssinatura(x->dir)) + 1;
    return x;
}

static Assinatura* rotEsqAssinatura(Assinatura* x) {
    Assinatura* y = x->dir;
    Assinatura* T2 = y->esq;
    y->esq = x; x->dir = T2;
    x->altura = maximo(alturaAssinatura(x->esq), alturaAssinatura(x->dir)) + 1;
    y->altura = maximo(alturaAssinatura(y->esq), alturaAssinatura(y->dir)) + 1;
    return y;
}

void balancearAssinatura(Assinatura **R) {
    int fb = FB_Assinatura(*R);
    if (fb == 2) {
        if (FB_Assinatura((*R)->esq) < 0) (*R)->esq = rotEsqAssinatura((*R)->esq);
        *R = rotDirAssinatura(*R);
    } else if (fb == -2) {
        if (FB_Assinatura((*R)->dir) > 0) (*R)->dir = rotDirAssinatura((*R)->dir);
        *R = rotEsqAssinatura(*R);
    }
}