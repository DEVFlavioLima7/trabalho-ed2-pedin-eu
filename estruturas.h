#ifndef ESTRUTURAS_H
#define ESTRUTURAS_H    


typedef struct noAssinatura {
    char cpf_assinante[15];
    int codigo_forma;
    char data_assinatura[15];
    char data_vencimento[15];
    float valor_assinatura;
    int altura; // <-- Essencial para o Exercício 2 
    struct noAssinatura *esq, *dir;  
} Assinatura;


typedef struct noAssinante {
    char cpf[15];
    char nome[50];
    char endereco[100];
    char data_nascimento[15];
    int altura;  
    struct noAssinante *esq, *dir;
} Assinante;


typedef struct noForma {
    int codigo_forma;
    int num_livros_mensais;
    int num_generos_mensais;
    char generos_escolhidos[100];
    char tipo_encarnacao[20];
    float valor_mensal;
    float valor_anual;
    struct noForma *prox;
} FormaAssinatura;


typedef struct noLivro {
    char ISBN[20];
    char titulo[100];
    char autor[50];
    char editora[50];
    int ano_publicacao;
    char edicao[20];
    int altura; 
    struct noLivro *esq, *dir;
} Livro;


typedef struct {
    int codigo_genero;
    char nome_genero[50];
    Livro *raiz_livros; 
} Genero;

#endif