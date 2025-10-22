#include<stdio.h>
#include<stdlib.h>

void create_vector(int **vector, int tam){
    *vector=(int*)calloc(sizeof(int), tam);
    if(*vector==NULL){
        printf("A criacao do vector falhou");
        exit(1);
    }
}

void add_positions(int **vector, int new_pos){
    int* temp=(int*)realloc(*vector, new_pos*sizeof(int));
    if(temp==NULL){
        printf("A geracao de novas posicoes falhou");
        exit(1);
    }
    *vector=temp;
}

int main(void){
    int tam;
    int* vector;

    printf("Insira o tamanho do vetor:\n");
    scanf("%d", &tam);
    create_vector(&vector, tam);
    for(int i=0;i<tam;i++){
        vector[i]=i+1;
        printf("Posicao[%d]: %d\n", i, vector[i]);
    }

    int new_tam;

    printf("Insira quantas posicoes extras deseja:\n");
    scanf("%d", &new_tam);

    add_positions(&vector, tam+new_tam);
    for(int i=tam;i<(tam+new_tam);i++){
        vector[i]=i+1;
        printf("Posicao extra[%d]: %d\n", i-tam, vector[i]);
    }

    printf("Imprimindo vector em sua totalidade:\n");
    for(int i=0;i<tam+new_tam;i++)
        printf("[%d]:%d\n", i, vector[i]);

    free(vector);
}
