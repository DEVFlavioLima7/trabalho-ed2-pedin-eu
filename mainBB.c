#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "assinantes.h"
int main() {
    Assinante* raizAssinantes = NULL; 
    int opcao;
    char cpf[15], nome[100], endereco[150], data_nasc[11];

    do {
        printf("\n--- CLUBE DO LIVRO (UFPI) ---");
        printf("\n1 - Cadastrar Assinante");
        printf("\n2 - Mostrar Todos os Assinantes");
        printf("\n0 - Sair");
        printf("\nEscolha uma opcao: ");
        scanf("%d", &opcao);
        setbuf(stdin, NULL); 

        switch(opcao) {
            case 1:
                printf("\n--- Cadastro de Assinante ---");
                printf("CPF: ");
                fgets(cpf, 15, stdin);
                cpf[strcspn(cpf, "\n")] = 0;

                printf("Nome: ");
                fgets(nome, 100, stdin);
                nome[strcspn(nome, "\n")] = 0;

                printf("Endereco: ");
                fgets(endereco, 150, stdin);
                endereco[strcspn(endereco, "\n")] = 0;

                printf("Data de Nascimento (dd/mm/aaaa): ");
                fgets(data_nasc, 11, stdin);
                data_nasc[strcspn(data_nasc, "\n")] = 0;

                raizAssinantes = inserirAssinante(raizAssinantes, cpf, nome, endereco, data_nasc);
                break;

            case 2:
                printf("\n--- Lista de Assinantes (Ordem por CPF) ---\n");
                if (raizAssinantes == NULL) {
                    printf("Nenhum assinante cadastrado ainda.\n");
                } else {
                    mostrarAssinantes(raizAssinantes);
                }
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