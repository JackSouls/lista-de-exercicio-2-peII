#include <stdio.h>
#include <string.h>
#include <errno.h>
#include "controleEstoque.h"
#include "produto.h"

int inserirProduto(const char *arquivo, Produto p){
    //abre o arquivo em modo binário
    FILE *file = fopen(arquivo, "ab");
    //verifica se o arquivo abriu corretamente
    if(file == NULL){
        return 0;
    }

    //adiciona ao arquivo o Produto p passado a função, logo após fecha o arquivo
    size_t escritos = fwrite(&p, sizeof(Produto), 1, file);
    fclose(file);

    //verifica a quantidade de items adicionados ao arquivo.
    if(escritos == 1){
        return 1;
    } else {
        return 0;
    }
}

float listarProdutos(const char *arquivo){
    //abre o arquivo e verifica se deu certo
    FILE *file = fopen(arquivo, "rb");
    if(file == NULL){
        //caso não tenho dado errno verifica se o erro foi arquivo não existente "ENOENT", mostrando a mensagem correta de erro
        if(errno == ENOENT){
            printf("\nArquivo não existe.");
            return 0.0f;
        } else {
            printf("\nErro ao abrir o arquivo.");
            return 0.0f;
        }
    }
    
    Produto p;
    float total = 0.0f;

    //lê o arquivo, mostrando cada dado na tela e soma o valor total dos produtos em estoque
    while(fread(&p, sizeof(Produto), 1, file) == 1){
        printf("\nID : %d |\nNome : %s|\nQtd : %d|\nPreço : %.2f|", p.id, p.nome, p.quantidade, p.preco);
        total += p.quantidade * p.preco;
    }
    fclose(file);
    return total;
}

int buscarProdutoPorId(const char *arquivo, int id, Produto *resultado){
     FILE *file = fopen(arquivo, "rb");
    if(file == NULL){
        //caso não tenho dado errno verifica se o erro foi arquivo não existente "ENOENT", mostrando a mensagem correta de erro
        if(errno == ENOENT){
            printf("\nArquivo não existe.");
            return 0.0f;
        } else {
            printf("\nErro ao abrir o arquivo.");
            return 0.0f;
        }
    }
    
    Produto p;

    //lê o arquivo, procurando o produto com id correspondente, atribui ele ao ponteiro *resultado e retorna 1, encerrando a função.
    while(fread(&p, sizeof(Produto), 1, file) == 1){
        if(p.id == id){
            *resultado = p;
            fclose(file);
            return 1;
        }
    }
    //caso ele saia do laço while, significa que ele não encontrou um produto com id correspondente, fecha o arquivo e retorna 0.
    fclose(file);
    return 0;
}
