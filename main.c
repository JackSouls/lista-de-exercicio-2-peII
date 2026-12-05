#include <stdio.h>
#include "exibirMenu.h"
#include "controleEstoque.h"
#include "popularP.h"

int main() {
    int menu = 0;
    int idAtual = 0;
    int idBusca = 0;
    float total = 0.0f;
    Produto p;

    do{
        menu = exibirMenu();
        switch(menu){
            case 1:
                p = popularP(idAtual,p);
                idAtual = p.id;
                inserirProduto(ARQUIVO,p);
                break;
            
            case 2:
                total = listarProdutos(ARQUIVO);
                printf("\nValor Total em Estoque : %.2f", total);
                break;
            
            case 3:
                printf("\nDigite iD para busca : ");
                scanf("%d", &idBusca);
                buscarProdutoPorId(ARQUIVO, idBusca, &p);
                printf("\nID : %d |\nNome : %s|\nQtd : %d|\nPreço : %.2f|", p.id, p.nome, p.quantidade, p.preco);
                break;

            default:
                printf("\nOpção invalida ou não implementada.");
                break;
        }
    }while(menu != 0);
}