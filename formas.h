#ifndef FORMAS_H
#define FORMAS_H
#include "estruturas.h"

FormaAssinatura* criarNoForma(int codigo_forma, int num_livros_mensais, int num_generos_mensais, char generos_escolhidos[], char tipo_encarnacao[], float valor_mensal, float valor_anual);

FormaAssinatura* buscarForma(FormaAssinatura* inicio, int codigo_forma);

FormaAssinatura* inserirForma(FormaAssinatura* inicio, int codigo_forma, int num_livros_mensais, int num_generos_mensais, char generos_escolhidos[], char tipo_encarnacao[], float valor_mensal, float valor_anual);

void mostrarFormas(FormaAssinatura* inicio);

void liberarFormas(FormaAssinatura* lista);

#endif

