#ifndef PRODUTO_H
#define PRODUTO_H
#define ARQUIVO "estoque.dat"

typedef struct {
    int id;
    char nome[50];
    int quantidade;
    float preco;
} Produto;

#endif