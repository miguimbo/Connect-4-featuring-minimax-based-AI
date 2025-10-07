#include <stdio.h>
#include <stdlib.h>
#include "minimax.h"
#include"4enratlla.h"


int min(int a, int b){
    return (a < b) ? a : b;
}

int max(int a, int b){
    return (a > b) ? a : b;
}

int calcular_num_fills(int **tauler, int columnes){
    int fills = 0;
    for(int i=0; i<columnes; i++){
        if(!comprova_col_plena(tauler, i))
            fills += 1;
    }
    return fills;
}

int *crear_vect_columna(Node *p, int columnes){
    int *v = malloc((p->n_fills) * (sizeof(int)));

    int k = 0;
    for(int i=0; i<columnes; i++){
        if(!comprova_col_plena(p->tauler, i)){
            v[k]=i;
            k++;
        }
    }
    return v;
}

Node *inicialitzar_Node(int **tauler, int files, int columnes, int ordre){
    Node *arrel = malloc(sizeof(Node));

    arrel->tauler = (int **)malloc(files * sizeof(int *));
    for(int i=0; i<files; i++) {
        arrel->tauler[i] = (int *)malloc(columnes * sizeof(int));
    }
    copiar_tauler(arrel->tauler, tauler, files, columnes); //Li donem al node el tauler que ens trobem, aquí ja tenim arrel->tauler

    arrel->n_fills = calcular_num_fills(tauler, columnes); //Nombre de possibles tirades

    arrel->fills = malloc(arrel->n_fills * sizeof(Node *)); //Reservem espai pels fills

    arrel->columna = crear_vect_columna(arrel, columnes); //Creem el vector amb les possibles tirades

    arrel->puntuacio = funcio_heuristica(arrel->tauler, files, columnes, ordre, 0);

    return arrel;
}

Node *crear_Node(Node *pare, int files, int columnes, int nivell, int num_fill, int torn, int ordre, int dificultat){
	Node *p = malloc(sizeof(Node));

	p->tauler = (int **)malloc(files * sizeof(int *));
    for(int i=0; i<files; i++){
        p->tauler[i] = (int *)malloc(columnes * sizeof(int));
    }
	copiar_tauler(p->tauler, pare->tauler, files, columnes); //Important per tenir diferents memòries assignades i no afectar al tauler pare

    int tirada = pare->columna[num_fill];
    int fila = actualitzar_tauler(p->tauler, files, torn, &tirada); //tenim el tauler actualitzat

    if(verificar_victoria(p->tauler, files, columnes, &fila, tirada)){
        p->n_fills = 0;
        p->fills = NULL;
        p->columna = NULL;
        p->puntuacio = funcio_heuristica(p->tauler, files, columnes, ordre, nivell);
    }
	else if(nivell<dificultat){
		p->n_fills = calcular_num_fills(p->tauler, columnes);
		p->fills = malloc(p->n_fills * sizeof(Node *));
		p->columna = crear_vect_columna(p, columnes);
		p->puntuacio = funcio_heuristica(p->tauler, files, columnes, ordre, nivell);
	}
	else{
		p->n_fills = 0;
		p->fills = NULL;
		p->columna = NULL;
		p->puntuacio = funcio_heuristica(p->tauler, files, columnes, ordre, nivell);
	}
	return p;
}

void crear_nivell(Node *pare, int files, int columnes, int nivell, int torn, int ordre, int dificultat){ //Creem els fills d'un node
	for(int i=0; i<pare->n_fills ;i++){
		pare->fills[i] = crear_Node(pare, files, columnes, nivell, i, torn, ordre, dificultat);
	}
}

void crear_nivells_arbre(Node *pare, int files, int columnes, int nivell, int torn, int ordre, int dificultat){ //Creem nivells de fills fins arribar al nivell dificultat(recursivament)
    if(nivell<=dificultat){
        crear_nivell(pare, files, columnes, nivell, torn, ordre, dificultat);
        for(int i=0; i<pare->n_fills; i++) //Per nivell = dificultat, n_fills=0
            crear_nivells_arbre(pare->fills[i], files, columnes, nivell+1, torn+1, ordre, dificultat);
    }
}

void minimax_nivell(Node *pare, int nivell, int dificultat, int files, int columnes, int ordre){
    if(pare->n_fills == 0){ //Ja hem assignat al node la seva puntuació quan l'hem creat
        return;
    }

    int maxim = INT_MIN;
    int minim = INT_MAX;
    int escollir;

    //Pugem els valors de les fulles
    if(nivell%2 == 0){ //Nivell parell: escollim el valor màxim
        for(int i=0; i<pare->n_fills; i++){
            if(max(pare->fills[i]->puntuacio,maxim) == pare->fills[i]->puntuacio){
                maxim = pare->fills[i]->puntuacio;
                escollir = i;
            }
        }
        pare->puntuacio = maxim;
    }
    else if(nivell%2 == 1) { //Nivell senar: escollim el valor mínim
        for(int i=0; i<pare->n_fills; i++){
            if(min(pare->fills[i]->puntuacio, minim) == pare->fills[i]->puntuacio){
                minim = pare->fills[i]->puntuacio;
                escollir = i;
            }
        }
        pare->puntuacio = minim;
    }
    pare->col_escollida = pare->columna[escollir];
}

void minimax_arbre(Node *pare, int nivell, int dificultat, int files, int columnes, int ordre){
    if(nivell<=dificultat){
        for(int i=0; i<pare->n_fills; i++){
            minimax_arbre(pare->fills[i], nivell+1, dificultat, files, columnes, ordre);
        }
        minimax_nivell(pare, nivell, dificultat, files, columnes, ordre);
    }
}

void recorrer_arbre_recursiu(Node *p, int nivell){
    for(int j=0;j<nivell;j++) //Quan es crida la fucnió des del main, aquest for no es fa
        printf("      ");
    printf("Nivell = %i, columna escollida = %i, puntuacio = %i \n", nivell, p->col_escollida+1, p->puntuacio);
    /*
    if(nivell==2){
        imprimir_tauler(p->tauler, files, columnes); //si s'afegeix la funció s'han d'afegir files i columnes a recorrer_arbre_recursiu
    }
    */
    for(int i=0;i<p->n_fills;i++){
        recorrer_arbre_recursiu(p->fills[i],nivell+1);
    }
}

void alliberar_memoria_arbre(Node *p, int nivell, int dificultat){ //Falta implementar que cuando un tablero gana no tenga hijos -> por ahí no habrá memoria a liberar
      for(int i=0; i<p->n_fills; i++){
        alliberar_memoria_arbre(p->fills[i], nivell+1, dificultat);
     }
     if(nivell<dificultat){
        free(p->tauler);
        free(p->fills);
        free(p->columna);

     }
     free(p);
}

void torn_ordinador(int** tauler, int files, int columnes, int torn, int ordre, int dificultat, char nick_1[20], char nick_2[20]){
    Node *arrel = inicialitzar_Node(tauler, files, columnes, ordre);

    crear_nivells_arbre(arrel, files, columnes, 1, torn, ordre, dificultat);
    minimax_arbre(arrel, 0, dificultat, files, columnes, ordre);

    printf("Bob_el_manetes realitza tirada a la columna %i\n", arrel->col_escollida+1);

    int tirada = arrel->col_escollida;
    int fila = actualitzar_tauler(tauler, files, torn, &tirada);

    //recorrer_arbre_recursiu(arrel, 0); //per comprovar puntuacions

    imprimir_tauler(tauler, files, columnes);

    alliberar_memoria_arbre(arrel, 0, dificultat);

    if(verificar_victoria(tauler, files, columnes, &fila, tirada)){
        printf("El jugador %s ha guanyat, felicitats per la victoria!\n\n", (torn%2==0) ? nick_1 : nick_2);
        exit(0);
    }
}
