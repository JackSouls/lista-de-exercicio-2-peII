#include <stdio.h>
#include "exibirMenu.h"

int main() {
    int menu;
    do{
        menu = exibirMenu();
    } while (menu != 0);
    return 0;
}