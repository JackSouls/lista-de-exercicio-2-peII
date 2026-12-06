#ifndef CONTROLEESTOQUE_H
#define CONTROLEESTOQUE_H
#include "produto.h"
int inserirProduto(const char *arquivo, Produto p);
float listarProdutos(const char *arquivo);
int buscarProdutoPorId(const char *arquivo, int id, Produto *resultado);
int ajustarQuantidade(const char *arquivo, int id, int delta);
int ajustarPreco(const char *arquivo, int id, float novoPreco);
int removerProduto(const char *arquivo, int id);
long contarProdutos(const char *arquivo);
#endif