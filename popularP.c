#include <stdio.h>
#include <string.h>
#include "popularP.h"

Produto popularP(int idAtual, Produto p){
    idAtual++;
    p.id = idAtual;
    
    printf("\nNome: ");
    fgets(p.nome, sizeof(p.nome), stdin);
    p.nome[strcspn(p.nome, "\n")] = '\0';

    do{
        printf("\nQuantidade: ");
        scanf("%d", &p.quantidade);
        if(p.quantidade < 0)
            printf("\nValor de quantidade invalido. Inserir valor maior ou igual a 0");
        } while (p.quantidade < 0);

    do{
        printf("\nPreço: ");
        scanf("%f", &p.preco);
        if(p.preco <= 0)
            printf("\nValor de preço invalido. Inserir valor maior que 0");
        } while (p.preco <= 0);
        return p;
}