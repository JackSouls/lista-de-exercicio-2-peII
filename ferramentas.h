#ifndef FERRAMENTAS_H
#define FERRAMENTAS_H
#include "produto.h"
Produto popularP(Produto p, const char *arquivo);
int exibirMenu();
void limparBuffer();
FILE *abrirArquivoSeguro(const char *arquivo, const char *modo);
int proximoId(const char *arquivo);
#endif 