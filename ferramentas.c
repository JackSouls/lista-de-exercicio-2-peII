#include <stdio.h>
#include <string.h>
#include <errno.h>
#include "ferramentas.h"
#include "produto.h"

FILE *abrirArquivoSeguro(const char *arquivo, const char *modo){
    FILE *file = fopen(arquivo, modo);
    if(file == NULL){
        if(errno == ENOENT){
            printf("\nArquivo não existe.");
        } else {
            printf("\nErro ao abrir o arquivo.");
        }
        return NULL;
    }

    return file;
}

void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int exibirMenu (){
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
}

int proximoId(const char *arquivo){
    Produto p;
    int maior_id = 0;

    FILE *file = abrirArquivoSeguro(arquivo, "rb");
    if(file == NULL){
         if(errno == ENOENT){
            printf("\nArquivo não existe. ID 1");
            return 1;
        }
    }

    while(fread(&p, sizeof(Produto), 1, file) == 1 ){
        if(p.id > maior_id){
            maior_id = p.id;
        }
    }

    fclose(file);
    return maior_id + 1;
}

Produto popularP(Produto p, const char *arquivo){
    int idAtual = proximoId(arquivo);
    p.id = idAtual;
    
    printf("\nNome: ");
    fgets(p.nome, sizeof(p.nome), stdin);
    p.nome[strcspn(p.nome, "\n")] = '\0';

    do{
        printf("\nQuantidade: ");
        scanf("%d", &p.quantidade);
        if(p.quantidade < 0)
            printf("\nValor de quantidade invalido. Inserir valor maior ou igual a 0");
        } while (p.quantidade < 0);

    do{
        printf("\nPreço: ");
        scanf("%f", &p.preco);
        if(p.preco <= 0)
            printf("\nValor de preço invalido. Inserir valor maior que 0");
        } while (p.preco <= 0);
        return p;
}