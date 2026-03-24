#ifndef ESTRUTURAS_H
#define ESTRUTURAS_H    


//arvore binaria assinaturas
typedef struct noAssinatura{
    char cpf_assinante[15];
    int codigo_forma;
    char data_assinatura[15];
    char data_vencimento[15];
    float valor_assinatura;
    struct noAssinatura *esq, *dir;  
}Assinatura;


//Aqui é a arvore binaria usuarios
typedef struct noAssinante{
    char cpf[15];
    char nome[50];
    char endereco[100];
    char data_nascimento[15];
    struct noAssinante *esq, *dir;
} Assinante;


//Lista denamica de formas de assinatura
typedef struct noForma{
    int codigo_forma;
    int num_livros_mensais;
    int num_generos_mensais;
    char generos_escolhidos[100];
    char tipo_encarnacao[20];
    float valor_mensal;
    float valor_anual;
    struct noForma *prox;
}FormaAssinatura;

//arvore binaria livros 
typedef struct noLivro{
    char ISBN[20];
    char titulo[100];
    char autor[50];
    char editora[50];
    int ano_publicacao;
    char edicao[20];
    struct noLivro *esq, *dir;
} Livro;

//Lista estatica de generos
typedef struct {
    int codigo_genero;
    char nome_genero[50];
    Livro *raiz_livros;

} Genero;


//arvore binaria livros 


#endif 