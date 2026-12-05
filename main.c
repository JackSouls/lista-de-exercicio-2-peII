#include <stdio.h>
#include "exibirMenu.h"
#include "inserirProduto.h"
#include "popularP.h"

int main() {
    int menu = 0;
    int idAtual = 0;
    Produto p;

    do{
        menu = exibirMenu();
        switch(menu){
            case 1:
                p = popularP(idAtual,p);
                idAtual = p.id;
                inserirProduto(ARQUIVO,p);
                break;
                
            default:
                printf("\nOpção invalida ou não implementada.");
                break;
        }
    }while(menu != 0);
    
}