#ifndef AVL_UTILS_H
#define AVL_UTILS_H

#include "estruturas.h"

// --- Funções de Utilidade Geral ---
int maximo(int a, int b);

// --- Balanceamento para Livros ---
int alturaLivro(Livro* n);
int FB_Livro(Livro* n);
void balancearLivro(Livro **R);

// --- Balanceamento para Assinantes ---
int alturaAssinante(Assinante* n);
int FB_Assinante(Assinante* n);
void balancearAssinante(Assinante **R);

// --- Balanceamento para Assinaturas ---
int alturaAssinatura(Assinatura* n);
int FB_Assinatura(Assinatura* n);
void balancearAssinatura(Assinatura **R);

#endif