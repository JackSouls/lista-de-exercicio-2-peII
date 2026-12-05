#ifndef CONTROLEESTOQUE_H
#define CONTROLEESTOQUE_H
#include "produto.h"
int inserirProduto(const char *arquivo, Produto p);
float listarProdutos(const char *arquivo);
int buscarProdutoPorId(const char *arquivo, int id, Produto *resultado);
#endif