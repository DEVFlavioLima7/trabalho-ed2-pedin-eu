#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "assinantes.h"
#include "formas.h"
#include "cadAssinaturas.h"
#include "generos.h" // Adicionado para Item IV

int main() {
    // Cabeças das estruturas
    Assinante* raizAssinantes = NULL; 
    FormaAssinatura* listaFormas = NULL; 
    Assinatura* raizVendas = NULL; 
    
    // Lista de Gêneros (Item IV)
    Genero listaGeneros[10];
    int total_generos = 0; 

    // VARIÁVEIS DE CONTROLE (Corrigido: Adicionado 'opcao')
    int opcao; 
    
    // Suas variáveis auxiliares
    char cpf[15], nome[100], endereco[150], data_nasc[11];
    int cod_f, liv_m, gen_m;
    char gen_esc[100], encad[20];
    float v_men, v_anu;
    
    // Auxiliares para Venda e Remoção
    char data_venc[11], data_hoje[11];
    float valor_pago;

    // Auxiliares para Gênero e Livro (Item IV)
    int cod_g, ano_p;
    char nome_g[50], isbn[20], titulo[100], autor[50], edit[50], edic[20];

    do {
        printf("\n--- CLUBE DO LIVRO (UFPI) ---");
        printf("\n1 - Cadastrar Assinante (ABB)");
        printf("\n2 - Cadastrar Forma de Assinatura (Lista)");
        printf("\n3 - EFETUAR ASSINATURA/VENDA (ABB - Item III)");
        printf("\n4 - Relatorios (Mostrar Tudo)");
        printf("\n5 - Cadastrar Genero e Primeiro Livro (Item IV)");
        printf("\n6 - Remover Assinatura Vencida (Item XIV)");
        printf("\n0 - Sair");
        printf("\nEscolha uma opcao: ");
        scanf("%d", &opcao);
        setbuf(stdin, NULL); 

        switch(opcao) {
            case 1:
                printf("\n--- Novo Assinante ---");
                printf("CPF: "); fgets(cpf, 15, stdin); cpf[strcspn(cpf, "\n")] = 0;
                printf("Nome: "); fgets(nome, 100, stdin); nome[strcspn(nome, "\n")] = 0;
                raizAssinantes = inserirAssinante(raizAssinantes, cpf, nome, "Rua Exemplo", "01/01/2000");
                break;

            case 2:
                // Validação: Só cadastra forma se houver gênero
                if (total_generos == 0) {
                    printf("\n[Erro] Cadastre um Genero primeiro (Opcao 5)!\n");
                } else {
                    printf("\n--- Nova Forma de Assinatura ---");
                    printf("Codigo: "); scanf("%d", &cod_f);
                    printf("Valor Mensal: "); scanf("%f", &v_men);
                    setbuf(stdin, NULL);
                    listaFormas = inserirForma(listaFormas, cod_f, 1, 1, "Geral", "Capa Dura", v_men, v_men*12);
                }
                break;

            case 3:
                printf("\n--- Efetuar Assinatura (Venda) ---");
                printf("CPF do Assinante: "); fgets(cpf, 15, stdin); cpf[strcspn(cpf, "\n")] = 0;
                printf("Codigo da Forma Escolhida: "); scanf("%d", &cod_f);
                setbuf(stdin, NULL);
                printf("Data Vencimento (dd/mm/aaaa): ");
                fgets(data_venc, 11, stdin); data_venc[strcspn(data_venc, "\n")] = 0;
                printf("Valor a Pagar: "); scanf("%f", &valor_pago);

                raizVendas = inserirAssinatura(raizVendas, cpf, cod_f, "01/04/2026", data_venc, valor_pago, raizAssinantes, listaFormas);
                break;

            case 4:
                printf("\n--- EXIBINDO DADOS DO SISTEMA ---");
                printf("\n[ASSINANTES]:\n"); mostrarAssinantes(raizAssinantes);
                printf("\n[FORMAS]:\n"); mostrarFormas(listaFormas);
                printf("\n[VENDAS ATIVAS]:\n"); mostrarAssinaturasEfetuadas(raizVendas);
                printf("\n[GENEROS E LIVROS]:\n"); mostrarTodosGenerosELivros(listaGeneros, total_generos);
                break;

            case 5:
                printf("\n--- Cadastro de Genero e Livro ---");
                printf("Cod Genero: "); scanf("%d", &cod_g); setbuf(stdin, NULL);
                printf("Nome Genero: "); fgets(nome_g, 50, stdin); nome_g[strcspn(nome_g, "\n")] = 0;
                printf("ISBN Livro: "); fgets(isbn, 20, stdin); isbn[strcspn(isbn, "\n")] = 0;
                printf("Titulo: "); fgets(titulo, 100, stdin); titulo[strcspn(titulo, "\n")] = 0;
                printf("Autor: "); fgets(autor, 50, stdin); autor[strcspn(autor, "\n")] = 0;
                printf("Editora: "); fgets(edit, 50, stdin); edit[strcspn(edit, "\n")] = 0;
                printf("Ano: "); scanf("%d", &ano_p); setbuf(stdin, NULL);
                printf("Edicao: "); fgets(edic, 20, stdin); edic[strcspn(edic, "\n")] = 0;

                inserirGenero(listaGeneros, &total_generos, cod_g, nome_g, isbn, titulo, autor, edit, ano_p, edic);
                break;

            case 6:
                printf("\n--- Remover Assinatura Vencida ---");
                printf("CPF: "); fgets(cpf, 15, stdin); cpf[strcspn(cpf, "\n")] = 0;
                printf("Data Hoje (AAAA/MM/DD): ");
                fgets(data_hoje, 11, stdin); data_hoje[strcspn(data_hoje, "\n")] = 0;

                raizVendas = removerAssinaturaVencida(raizVendas, cpf, data_hoje);
                break;

            case 0: printf("Saindo...\n"); break;
            default: printf("Opcao invalida!\n");
        }
    } while(opcao != 0);

    return 0;
}