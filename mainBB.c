#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "assinantes.h"
#include "formas.h" // Novo include

int main() {
    // Cabeças das estruturas
    Assinante* raizAssinantes = NULL; 
    FormaAssinatura* listaFormas = NULL; // Início da lista dinâmica
    
    // Variáveis de controle
    int opcao;
    int total_generos = 1; // Temporário em 1 para permitir o teste do Item II

    // Variáveis auxiliares para leitura
    char cpf[15], nome[100], endereco[150], data_nasc[11];
    int cod_f, liv_m, gen_m;
    char gen_esc[100], encad[20];
    float v_men, v_anu;

    do {
        printf("\n--- CLUBE DO LIVRO (UFPI) ---");
        printf("\n1 - Cadastrar Assinante (ABB)");
        printf("\n2 - Cadastrar Forma de Assinatura (Lista Dinamica)");
        printf("\n3 - Mostrar Todos os Assinantes");
        printf("\n4 - Mostrar Formas de Assinatura");
        printf("\n0 - Sair");
        printf("\nEscolha uma opcao: ");
        scanf("%d", &opcao);
        setbuf(stdin, NULL); 

        switch(opcao) {
            case 1:
                printf("\n--- Cadastro de Assinante ---");
                printf("CPF: ");
                fgets(cpf, 15, stdin); cpf[strcspn(cpf, "\n")] = 0;
                printf("Nome: ");
                fgets(nome, 100, stdin); nome[strcspn(nome, "\n")] = 0;
                printf("Endereco: ");
                fgets(endereco, 150, stdin); endereco[strcspn(endereco, "\n")] = 0;
                printf("Nascimento (dd/mm/aaaa): ");
                fgets(data_nasc, 11, stdin); data_nasc[strcspn(data_nasc, "\n")] = 0;

                raizAssinantes = inserirAssinante(raizAssinantes, cpf, nome, endereco, data_nasc);
                break;

            case 2:
                printf("\n--- Cadastro de Forma de Assinatura ---");
                if (total_generos == 0) {
                    printf("[ERRO] Cadastre um genero primeiro (Requisito do Item II).\n");
                } else {
                    printf("Codigo da Forma: ");
                    scanf("%d", &cod_f);
                    printf("Qtd Livros Mensais: ");
                    scanf("%d", &liv_m);
                    printf("Qtd Generos Mensais: ");
                    scanf("%d", &gen_m);
                    setbuf(stdin, NULL);
                    
                    printf("Generos Escolhidos: ");
                    fgets(gen_esc, 100, stdin); gen_esc[strcspn(gen_esc, "\n")] = 0;
                    
                    printf("Tipo Encadernacao: ");
                    fgets(encad, 20, stdin); encad[strcspn(encad, "\n")] = 0;
                    
                    printf("Valor Mensal: ");
                    scanf("%f", &v_men);
                    printf("Valor Anual: ");
                    scanf("%f", &v_anu);

                    listaFormas = inserirForma(listaFormas, cod_f, liv_m, gen_m, gen_esc, encad, v_men, v_anu);
                }
                break;

            case 3:
                printf("\n--- Lista de Assinantes ---\n");
                mostrarAssinantes(raizAssinantes);
                break;

            case 4:
                mostrarFormas(listaFormas);
                break;

            case 0:
                printf("Saindo...\n");
                break;

            default:
                printf("Opcao invalida!\n");
        }
    } while(opcao != 0);

    return 0;
}