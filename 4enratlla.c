#include <stdio.h>
#include <stdlib.h>
#include<string.h>
#include<limits.h>
#include"4enratlla.h"
#include"minimax.h"


#define Tauler_min 4
#define Tauler_max 16


void main() {
    //Declarem variables
    int partida, ordre, dificultat;
    int files, columnes;
    char nick_1[20], nick_2[20];
    char X = 'X';
    char O = 'O';

    //Demanem dades i tauler
    printf("Vols jugar contra una persona (1) o contra el programa (2)? ");
    scanf("%i", &partida);

    if(partida == 1){
        printf("\nNickname del jugador 1: ");
        scanf("%19s", nick_1); //Només llegim tants caràcters com caben al char
        printf("Nickname del jugador 2: ");
        scanf("%19s", nick_2);
        printf("\nDe quines dimensions voleu el tauler? (Entre 4x4 i 16x16)\n");
    }
    else if(partida == 2){
        printf("Quin nivell de dificultat vols? (1 = facil, 2 = mitja, 3 = dificil): ");
        scanf("%i", &dificultat);
        dificultat = dificultat*2;
        printf("Vols que el programa jugui primer (1) o segon (2)? ");
        scanf("%i", &ordre);

        if(ordre == 1){
            strcpy(nick_1, "Bob_el_manetes");
            printf("\nEl programa jugara sota el nick: %s\n", nick_1);
            printf("Nickname del jugador: ");
            scanf("%19s", nick_2);
        }
        else if(ordre == 2){
            printf("\nNickname del jugador: ");
            scanf("%19s", nick_1);
            strcpy(nick_2, "Bob_el_manetes");
            printf("El programa jugara sota el nick: %s\n", nick_2);
            printf("\nDe quines dimensions vols el tauler? (Entre 4x4 i 16x16)\n");
        }
    }
    printf("Files: ");
    scanf("%i", &files);
    printf("Columnes: ");
    scanf("%i", &columnes);


    while(columnes>Tauler_max || files>Tauler_max || columnes<Tauler_min || files<Tauler_min){ //Idees de tauler massa creatives
        printf("\nTria un tamany del tauler no tan creatiu (de 4x4 a 16x16).\n");
        printf("\nDe quines dimensions voleu el tauler?\nFiles: ");
        scanf("%i", &files);
        printf("Columnes: ");
        scanf("%i", &columnes);
    }

    int **tauler = (int **)malloc(files * sizeof(int *)); //Declarem i assignem memòria pel tauler
    for (int i=0; i<files; i++){
        tauler[i] = (int *)malloc(columnes * sizeof(int));
    }

    inicialitzar_tauler(tauler, files, columnes); //*tauler seria com cridar tauler[0], estem cridant només el primer espai de memòria del vector (no té sentit)
    imprimir_tauler(tauler, files, columnes);

    int tirada;
    if(partida == 1){
        for(int torn=0; torn<files*columnes; torn++) //Bucle on succeeix la partida
            torn_huma(tauler, torn, tirada, files, columnes, nick_1, nick_2, X, O);
    }
    else if(partida == 2){
        for(int torn=0; torn<files*columnes; torn++){
            if(ordre == 1){
                torn_ordinador(tauler, files, columnes, torn, ordre, dificultat, nick_1, nick_2);
                torn++;
                torn_huma(tauler, torn, tirada, files, columnes, nick_1, nick_2, X, O);
            }
            else if(ordre == 2){
                torn_huma(tauler, torn, tirada, files, columnes, nick_1, nick_2, X, O);
                torn++;
                torn_ordinador(tauler, files, columnes, torn, ordre, dificultat, nick_1, nick_2);
            }
        }
    }

    printf("Empat tecnic, el tauler es ple.\n");
    // Si arribem aquí és que el bucle ha arribat a torn=files*columnes -> empat tècnic
    free(tauler);
    exit(0);
}

void inicialitzar_tauler(int **tauler, int files, int columnes){
    for(int i=0; i<files; i++){
            for(int j=0; j<columnes; j++){
                tauler[i][j] = 0;
            }
    }
}

void copiar_tauler(int **tauler_sortida, int **tauler_entrada, int files, int columnes){
    for(int i=0; i<files; i++){
        for(int j=0; j<columnes; j++){
            tauler_sortida[i][j] = tauler_entrada[i][j];
        }
    }
}

void imprimir_tauler(int **tauler, int files, int columnes){
    printf("\n");
    for(int j=0; j<columnes; j++){ //Senyalitzem columnes
        if(j<10) //Per cuadrar els números amb les columnes
            printf("   %i ", j+1);
        else
            printf("  %i ", j+1);
    }
    printf("\n");
    for(int i=0; i<files; i++){
        for(int j=0; j<columnes; j++){
            if(tauler[i][j] == 1){
                printf("|| X ");
            }
            else if(tauler[i][j] == 2){
                printf("|| O ");
            }
            else printf("||   ");
        }
        printf("||\n");
    }
    printf("\n");
}

int comprova_col_plena(int** tauler, int tirada){
    return (tauler[0][tirada] == 0) ? 0 : 1;
}

void demanar_tirada(int **tauler, int torn, int *tirada, int columnes, char nick_1[20], char nick_2[20], char X, char O){
    do{ //Ho demanem al menys un cop
        printf("Torn de %s (fitxa %c), on vols llancar fitxa? (1 - %i): ", (torn%2==0) ? nick_1 : nick_2, (torn%2==0) ? X : O, columnes); //condició ? valor_si_vertader : valor_si_fals
        scanf("%i", tirada);
        (*tirada)--; //Per tenir la tirada en termes de la matriu tauler[i][j]

        if(*tirada<0 || *tirada>=columnes) //Fitxa fora del tauler
            printf("\nError: fes la tirada dins del tauler, si es possible :D\n\n");
        else if(tauler[0][*tirada] != 0)
            printf("\nError: aquesta columna es plena, tria una que no ho estigui.\n\n");
    }
    while(*tirada<0 || *tirada>=columnes || tauler[0][*tirada] != 0); //Es repeteix si es compleixen les condicions
}

int actualitzar_tauler(int **tauler, int files, int torn, int *tirada){
    for(int i=files-1; i>=0; i--){ //Més eficient/ràpid començar per les últimes files
        if(tauler[i][*tirada] == 0){
            tauler[i][*tirada] = (torn%2==0) ? 1 : 2;
            return i; //Guardem la fila on és la nova fitxa per verificar_victoria
        }
    }
}

int verificar_victoria(int** tauler, int files, int columnes, int* fila, int tirada){
    //Victòria horitzontal
    for(int i=tirada-3; i<=tirada; i++){
        if(i>=0 && i+3<columnes &&
        tauler[*fila][i] == tauler[*fila][i+1] &&
        tauler[*fila][i] == tauler[*fila][i+2] &&
        tauler[*fila][i] == tauler[*fila][i+3]){
            return 1;
        }
    }
    //Victòria vertical
    if(*fila+3<files &&
    tauler[*fila][tirada] == tauler[*fila+1][tirada] &&
    tauler[*fila][tirada] == tauler[*fila+2][tirada] &&
    tauler[*fila][tirada] == tauler[*fila+3][tirada]){
        return 1;
    }
    //Victòria diagonal \.
    for(int k=-3; k <= 0; k++){ //Emparellem creixement de files i columnes
        int i = *fila + k;
        int j = tirada + k;

        if(i>=0 && i+3<files && j>=0 && j+3<columnes &&
        tauler[i][j] == tauler[i+1][j+1] &&
        tauler[i][j] == tauler[i+2][j+2] &&
        tauler[i][j] == tauler[i+3][j+3]){
            return 1;
        }
    }
    //Victòria diagonal /
    for(int k=-3; k <= 0; k++){ //Emparellem creixement de files i columnes
        int i = *fila + k;
        int j = tirada - k;

        if(i>=0 && i+3<files && j>=0 && j-3>=0 &&
        tauler[i][j] == tauler[i+1][j-1] &&
        tauler[i][j] == tauler[i+2][j-2] &&
        tauler[i][j] == tauler[i+3][j-3]){
            return 1;
        }
    }
    return 0; //Si no es guanya la partida
}

void torn_huma(int** tauler, int torn, int tirada, int files, int columnes, char nick_1[20], char nick_2[20], char X, char O){
    demanar_tirada(tauler, torn, &tirada, columnes, nick_1, nick_2, X, O);

    int fila = actualitzar_tauler(tauler, files, torn, &tirada);
    imprimir_tauler(tauler, files, columnes);

    if(verificar_victoria(tauler, files, columnes, &fila, tirada)){
        printf("El jugador %s ha guanyat, felicitats per la victoria!\n\n", (torn%2==0) ? nick_1 : nick_2);
        exit(0);
    }
}

int calcular_puntuacio(int consecutives_ordinador, int consecutives_huma){
    int puntuacio = 0;
    if(consecutives_ordinador == 4)
        puntuacio += 100000; //Es guanya la partida
    if(consecutives_huma == 4)
        puntuacio -= 100000; //Es perd la partida
    if(consecutives_ordinador == 3)
        puntuacio += 100;
    if(consecutives_huma == 3)
        puntuacio -= 100;
    if(consecutives_ordinador == 2)
        puntuacio += 20;
    if(consecutives_huma == 2)
        puntuacio -= 20;
    return puntuacio;
}

int funcio_heuristica(int **tauler, int files, int columnes, int ordre, int nivell){ //Farà que el programa sigui més lent (comprova tot el tauler)
    int puntuacio = 0;
    int huma = (ordre == 1) ? 2 : 1;
    int columna_central_esq = columnes/2-1;
    int columna_central_drt = columnes/2; //columnes/2 dona la columna central dreta

    //Beneficiar jugar al centre del tauler
    for(int i=0; i<files; i++){
        for(int j=0; j<columnes; j++){
            int distancia_central = (columnes%2 == 0) ?
            min(abs(j-columna_central_esq), abs(j-columna_central_drt)) :
            abs(j-columna_central_drt);

            puntuacio += (tauler[i][j] == ordre) ? (columnes/2-distancia_central) : 0;
            puntuacio -= (tauler[i][j] == huma) ? (columnes/2-distancia_central) : 0;
        }
    }

    //Beneficiar tenir files
    for(int i=0; i<files; i++){
        for(int j=0; j<columnes; j++){
            int consecutives_ordinador = 0, consecutives_huma = 0;
            for(int k=0; k<4 && j+k<columnes; k++){ //Per no sortir-nos del tauler (per la dreta)
                if(tauler[i][j+k] == ordre)
                    consecutives_ordinador++;
                if(tauler[i][j+k] == huma)
                    consecutives_huma++;
            }
            puntuacio += calcular_puntuacio(consecutives_ordinador, consecutives_huma)/(nivell+1);
            //Donem importància als nivells propers
        }
    }

    //Beneficiar tenir columnes
    for(int i=0; i<files; i++){
        for(int j=0; j<columnes; j++){
            int consecutives_ordinador = 0, consecutives_huma = 0;
            for(int k=0; k<4 && i+k<files; k++){ //Per no sortir-nos del tauler (per abaix)
                if(tauler[i+k][j] == ordre)
                    consecutives_ordinador++;
                if(tauler[i+k][j] == huma)
                    consecutives_huma++;
            }
            puntuacio += calcular_puntuacio(consecutives_ordinador, consecutives_huma)/(nivell+1);
        }
    }

    //Beneficiar tenir diagonals \.
    for(int i=0; i<files; i++){
        for(int j=0; j<columnes; j++){
            int consecutives_ordinador = 0, consecutives_huma = 0;
            for(int k=0; k<4 && i+k<files && j+k<columnes; k++){ //Per no sortir-nos del tauler (dreta i abaix)
                if(tauler[i+k][j+k] == ordre)
                    consecutives_ordinador++;
                if(tauler[i+k][j+k] == huma)
                    consecutives_huma++;
            }
            puntuacio += calcular_puntuacio(consecutives_ordinador, consecutives_huma)/(nivell+1);
        }
    }

    //Beneficiar tenir diagonals /
    for(int i=3; i<files; i++){
        for(int j=0; j<columnes; j++){
            int consecutives_ordinador = 0, consecutives_huma = 0;
            for(int k=0; k<4 && i+k<files && j-k>=0; k++){ //Per no sortir-nos del tauler (esquerra i abaix)
                if(tauler[i+k][j-k] == ordre)
                    consecutives_ordinador++;
                if(tauler[i+k][j-k] == huma)
                    consecutives_huma++;
            }
            puntuacio += calcular_puntuacio(consecutives_ordinador, consecutives_huma)/(nivell+1);
        }
    }
    return puntuacio;
}


