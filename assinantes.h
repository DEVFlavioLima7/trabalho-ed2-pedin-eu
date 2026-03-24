#ifndef ASSINANTES_H
#define ASSINANTES_H
#include "estruturas.h"

Assinante* criarNoAssinante(char cpf[], char nome[], char endereco[], char data_nasc[]);

Assinante* buscarAssinante(Assinante* raiz, char cpf[]);

Assinante* inserirAssinante(Assinante* raiz, char cpf[], char nome[], char endereco[], char data_nasc[]);

void mostrarAssinantes(Assinante* raiz);

#endif



