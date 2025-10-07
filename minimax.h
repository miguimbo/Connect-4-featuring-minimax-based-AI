typedef struct node {
    int **tauler;
    int n_fills; //tamany de l'array dinàmic
	struct node **fills;
	int *columna;
    int puntuacio;
    int col_escollida;
} Node;



int min(int, int);
int max(int, int);
int calcular_num_fills(int**, int);
int *crear_vect_columna(Node*, int);
Node *inicialitzar_Node(int**, int, int, int);
Node *crear_Node(Node*, int, int, int, int, int, int, int);
void crear_nivell(Node*, int, int, int, int, int, int);
void crear_nivells_arbre(Node*, int, int, int, int, int, int);
void minimax_nivell(Node*, int, int, int, int, int);
void minimax_arbre(Node*, int, int, int, int, int);
void recorrer_arbre_recursiu(Node*, int);
void alliberar_memoria_arbre(Node*, int, int);
void torn_ordinador(int**, int, int, int, int, int, char[], char[]);

