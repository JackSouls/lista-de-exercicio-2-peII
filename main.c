#include <stdio.h>
#include "ferramentas.h"
#include "controleEstoque.h"

int main() {
    int menu = 0;
    int idBusca = 0;
    float total = 0.0f;
    Produto p;

    do{
        exibirMenu();
        scanf("%d", &menu);
        limparBuffer();
        switch(menu){
            case 0:
                break;

            case 1:
                p = popularP(p, ARQUIVO);
                inserirProduto(ARQUIVO,p);
                break;
            
            case 2:
                total = listarProdutos(ARQUIVO);
                printf("\nValor Total em Estoque : %.2f", total);
                break;
            
            case 3:
                printf("\nDigite iD para busca : ");
                scanf("%d", &idBusca);
                if(buscarProdutoPorId(ARQUIVO, idBusca, &p)){
                    printf("\nID : %d |\nNome : %s|\nQtd : %d|\nPreço : %.2f|", p.id, p.nome, p.quantidade, p.preco);
                } else {
                    printf("\nProduto não encontrado.");
                }
                break;
            
            case 4:
                printf("\nDigite iD para Ajustar Quantidade em Estoque : ");
                scanf("%d", &idBusca);
                if(buscarProdutoPorId(ARQUIVO, idBusca, &p)){
                    int opcaoEntSaida = 0;
                    int valorEntSaida = 0;
                    printf("\nEntrada ou saida de produto?\n1->Entrada\n2->Saida\nOpção:");
                    scanf("%d", &opcaoEntSaida);
                    switch(opcaoEntSaida){
                        case 1:
                            printf("\nValor de entrada (maior que 0): ");
                            scanf("%d", &valorEntSaida);
                            if(valorEntSaida <= 0){
                                printf("\nValor de entrada inválido.");
                            } else {
                                ajustarQuantidade(ARQUIVO, idBusca, valorEntSaida);
                            }
                            break;

                        case 2:
                            printf("\nValor de saida (maior que 0): ");
                            scanf("%d", &valorEntSaida);
                            if(valorEntSaida <= 0){
                                printf("\nValor de saida inválido.");
                            } else {
                                ajustarQuantidade(ARQUIVO, idBusca, valorEntSaida * -1);
                            }
                            break;

                        default:
                            printf("\nValor inválido");
                            break;
                    }
                } else {
                    printf("\nProduto não encontrado.");
                }
                break;
            
            case 5:
                printf("\nDigite iD para Ajustar Preço do Produto: ");
                scanf("%d", &idBusca);
                if(buscarProdutoPorId(ARQUIVO, idBusca, &p)){
                    float novoPreco = 0.0;
                    printf("\nDigite o novo preço: ");
                    scanf("%f", &novoPreco);
                    ajustarPreco(ARQUIVO, idBusca, novoPreco);
                } else {
                    printf("\nProduto não encontrado.");
                }
                break;

            case 6:
                printf("\nDigite iD para remoção: ");
                scanf("%d", &idBusca);
                removerProduto(ARQUIVO, idBusca);
                break;

            case 7:
                printf("\nTipos de produtos em estoque: %ld", contarProdutos(ARQUIVO));
                break;


            default:
                printf("\nOpção invalida ou não implementada.");
                break;
        }
    }while(menu != 0);

    printf("\nEncerrando o programa");
}