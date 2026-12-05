#include <stdio.h>
#include "exibirMenu.h"

void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int exibirMenu (){
    int opcao;
    printf("\n===== CONTROLE DE ESTOQUE =====");
    printf("\n1 - Inserir produto");
    printf("\n2 - Listar produtos");
    printf("\n3 - Buscar produto por ID");
    printf("\n4 - Ajustar quantidade em estoque");
    printf("\n5 - Ajustar preco");
    printf("\n6 - Remover produto");
    printf("\n7 - Contar produtos");
    printf("\n0 - Sair");
    printf("\nEscolha uma opcao:");

    scanf("%d", &opcao);
    limparBuffer();

    switch(opcao){
        case 1: 
            printf("\nOpção 1 ainda não implementada");
            return 1;
        case 2:
            printf("\nOpção 2 ainda não implementada");
            return 2;
        case 3:
            printf("\nOpção 3 ainda não implementada");
            return 3;
        case 4:
            printf("\nOpção 4 ainda não implementada");
            return 4;
        case 5:
            printf("\nOpção 5 ainda não implementada");
            return 5;
        case 6:
            printf("\nOpção 6 ainda não implementada");
            return 6;
        case 7:
            printf("\nOpção 7 ainda não implementada");
            return 7;
        default:
            printf("\nEncerrando programa");
            return 0;
    }
}