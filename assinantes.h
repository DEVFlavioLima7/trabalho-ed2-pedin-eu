#ifndef ASSINANTES_H
#define ASSINANTES_H
#include "estruturas.h"

Assinante* criarNoAssinante(char cpf[], char nome[], char endereco[], char data_nasc[]);

Assinante* buscarAssinante(Assinante* raiz, char cpf[]);

Assinante* inserirAssinante(Assinante* raiz, char cpf[], char nome[], char endereco[], char data_nasc[]);

void mostrarAssinantes(Assinante* raiz);

// Protótipo da remoção real do nó na árvore
Assinante* removerNoAssinante(Assinante* raiz, char cpf[]);

// Protótipo da função com a trava de segurança (Item xv)
Assinante* removerAssinanteComTrava(Assinante* raizAssinantes, Assinatura* raizVendas, char cpf[]);

void liberarAssinantesABB(Assinante* raiz);

#endif



