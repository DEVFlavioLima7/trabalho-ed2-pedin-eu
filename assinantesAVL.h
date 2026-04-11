#ifndef ASSINANTES_AVL_H
#define ASSINANTES_AVL_H
#include "estruturas.h"
#include "avl_utils.h"



Assinante* inserirAssinanteAVL(Assinante* no, char cpf[], char nome[], char end[], char nasc[]);

void mostrarAssinantesAVL(Assinante* raiz);

Assinante* removerAssinanteAVL(Assinante* raiz, char cpf[]);

Assinante* removerAssinanteComTravaAVL(Assinante* raizA, Assinatura* raizV, char cpf[]);

void liberarAssinantesAVL(Assinante* raiz);

#endif