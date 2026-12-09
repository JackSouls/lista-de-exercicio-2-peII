#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <stddef.h>
#include "controleEstoque.h"
#include "produto.h"
#include "ferramentas.h"

int inserirProduto(const char *arquivo, Produto p){
    //abre o arquivo em modo binário
    FILE *file = abrirArquivoSeguro(ARQUIVO, "ab");
    if(file == NULL)
        return 0;

    //adiciona ao arquivo o Produto p passado a função, logo após fecha o arquivo
    size_t escritos = fwrite(&p, sizeof(Produto), 1, file);
    fclose(file);

    //verifica se o item foi adiciona corretamente.
    if(escritos == 1){
        return 1;
    } else {
        return 0;
    }
}

float listarProdutos(const char *arquivo){
    //abre o arquivo e verifica se deu certo 
    FILE *file = abrirArquivoSeguro(arquivo, "rb");
    if(file == NULL)
       return 0.0f;
    
    Produto p;
    float total = 0.0f;

    //lê o arquivo, mostrando cada dado na tela e soma o valor total dos produtos em estoque
    while(fread(&p, sizeof(Produto), 1, file) == 1){
        printf("\nID : %d |\nNome : %s|\nQtd : %d|\nPreço : %.2f|\n", p.id, p.nome, p.quantidade, p.preco);
        total += p.quantidade * p.preco;
    }
    fclose(file);
    return total;
}

int buscarProdutoPorId(const char *arquivo, int id, Produto *resultado){
     FILE *file = abrirArquivoSeguro(arquivo, "rb");
    if(file == NULL)
       return 0;
    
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

int ajustarQuantidade(const char *arquivo, int id, int delta){
    Produto p;
    int nova_quantidade = 0;
    int encontrado = 0;

    FILE *file = abrirArquivoSeguro(arquivo, "r+b");
    if(file == NULL){
        return 0;
    }

    while(encontrado == 0 && fread(&p, sizeof(Produto), 1, file) == 1){
        if(p.id == id){
            nova_quantidade = p.quantidade + delta;
            if(nova_quantidade < 0){
                printf("\nEstoque insuficiente.");
                return 0;
            }
            p.quantidade = nova_quantidade;
            encontrado = 1;
        }
    }

    if(encontrado == 0){
        printf("\nID não encontrado.");
        fclose(file);
        return 0;
    }

    fseek(file, -(long) sizeof(Produto), SEEK_CUR);
    size_t escritos = fwrite(&p, sizeof(Produto), 1, file);
    fclose(file);
    

    if(escritos == 1){
        return 1;
    } else {
        printf("\nFalha ao gravar arquivo.");
        return 0;
    }
}

int ajustarPreco(const char *arquivo, int id, float novoPreco){
    int idEncontrado;
    int encontrado = 0;

    if(novoPreco <= 0){
        return 0;
    }


    FILE *file = abrirArquivoSeguro(arquivo, "r+b");
    if(file == NULL)
       return 0;

    
    while(encontrado == 0 && fread(&idEncontrado, sizeof(int), 1, file) == 1){
        if(idEncontrado == id){
            fseek(file, -(long) sizeof(int), SEEK_CUR);
            fseek(file, offsetof(Produto, preco), SEEK_CUR);
            fwrite(&novoPreco, sizeof(float), 1, file);
            fclose(file);
            encontrado = 1;
        }
        fseek(file, sizeof(Produto) - sizeof(int), SEEK_CUR);
    }

    if(encontrado){
        printf("\nPreço alterado");
        return 1;
    } else {
        printf("\nID não encontrado.");
        fclose(file);
        return 0;
    }
}

int removerProduto(const char *arquivo, int id){
    FILE *file = abrirArquivoSeguro(arquivo, "rb");
    FILE *fileTemp = abrirArquivoSeguro("temp.dat", "wb");
    Produto p;
    int idEncontrado = 0;


    if(file == NULL || fileTemp == NULL){
        return 0;
    }

    while(fread(&p, sizeof(Produto), 1, file) == 1){
        if(p.id != id){
            fwrite(&p, sizeof(Produto), 1, fileTemp);
        } else {
            idEncontrado = 1;
        }
    }
    fclose(file);
    fclose(fileTemp);

    remove(arquivo);
    rename("temp.dat", arquivo);

    if(idEncontrado){
        printf("\nProduto removido.");
        return 1;
    } else {
        printf("\nProduto não encontrado.");
        return 0;
    }
}

long contarProdutos(const char *arquivo){
    FILE *file = abrirArquivoSeguro(arquivo, "rb");
    long quantidadeProdutos = 0;
    
    if(file == NULL){
       return 0;
    }

    fseek(file, 0, SEEK_END);
    quantidadeProdutos = ftell(file)/sizeof(Produto);

    return quantidadeProdutos;
}