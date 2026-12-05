#include <stdio.h>
#include "inserirProduto.h"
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