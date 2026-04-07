#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>

#define LIN 10
#define COL 10


void printTab(char (*tab)[COL]){
    for (int i = 0; i < LIN; i++) {
        for(int j = 0; j< COL; j++) {
            printf("%c ", tab[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}


void checaCasas(char (*tab)[COL], char (*tabOculta)[COL], int linha, int coluna){
    // se já foi revelado, para
    if (tab[linha][coluna] != 'X'){
        return;
    }
    tab[linha][coluna] = tabOculta[linha][coluna];

    if (tabOculta[linha][coluna] != '0'){
        return;
    }

    for ( int i = linha - 1; i < linha + 2; i++ ){
        for (int j = coluna - 1; j < coluna + 2; j++){

            if (j < 0 || j>= COL || i < 0 || i>= LIN || (i == linha && j == coluna)){
                continue;
            } 
            if (i == linha && j == coluna){
                continue;
            }
            checaCasas(tab, tabOculta, i, j);
        }
    }
}

bool run(char (*tab)[COL], char (*tab_ocu)[COL]) {  
    bool continua = true;
    while(continua){
        printTab(tab);
        int L, C;
        printf("Qual parte do campo queres tocar? \n");
        scanf("%d %d", &L, &C);
        printf("\n");
        while (L < 0 || L >= LIN || C < 0 || C >= COL){
            printf("Casa inexistente !! \n");
            printf("Qual parte do campo queres tocar? \n");
            scanf("%d %d", &L, &C);
            printf("\n");
        }
        if (*(*(tab_ocu + L ) + C) == 'B'){
            printf("fuen fuen fueeeeen\n");
            printTab(tab_ocu);
            continua = false;
            break;
        }else{
            checaCasas(tab, tab_ocu, L, C);
        }
}
    return 0;
}

void inicializaTabuleiroVisivel(char (*tab)[COL]){
    for (int i = 0; i < LIN; i++) {
        for(int j = 0; j< COL; j++) {
            *(*(tab + i) + j) = 'X';     
        }
    }
}

void inicializaTabuleiroOculto(char (*tab)[COL]){
    for (int i = 0; i < LIN; i++) {
        for(int j = 0; j< COL; j++) {
            *(*(tab + i) + j) = '0';     
        }
    }
}


void addBombas(char (*tab_ocu)[COL], int quantidade){
    while (quantidade > 0){
        int i = rand()%LIN;
        int j = rand()%COL;
        if (*(*(tab_ocu + i) + j) != 'B') {
            *(*(tab_ocu + i) + j) = 'B';
            quantidade--;
        }
    }
}

void addNumeros(char (*tab_ocu)[COL]){
    // para cada bomba, vai incrementar os vizinhos
    for (int i = 0; i < LIN; i++){
        for (int j = 0; j < COL; j++){
            if (*(*(tab_ocu + i) + j) == 'B') {

                for (int k = j - 1; k < j + 2; k++){
                    for (int l = i - 1; l < i + 2; l++){
                        // verifica os limites

                        if (l < 0 || l >= LIN || k < 0 || k >= COL || *(*(tab_ocu + l) + k) == 'B'){
                            continue;
                        }
                        (*(*(tab_ocu + l) + k))++;
                    }
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    char tab_oculto[LIN][COL];
    char tab_visivel[LIN][COL];

    inicializaTabuleiroVisivel(tab_visivel); 
    inicializaTabuleiroOculto(tab_oculto);
    addBombas(tab_oculto, 10);
    addNumeros(tab_oculto);
    run(tab_visivel, tab_oculto);
    return 0;
}
