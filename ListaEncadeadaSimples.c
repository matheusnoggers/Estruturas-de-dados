#include<stdio.h>
#include<stdlib.h>
#include<conio.h>
#include<stdbool.h>
#include<locale.h>

typedef struct node{
    int value;
    struct node* next;
}Node;

typedef struct list{
    Node* head;
}List;

List* create_list(void){
    List* temp=(List*)malloc(sizeof(List));
    if(temp==NULL){
        printf("A geração da lista deu errado.");
        exit(1);
    }
    temp->head=NULL;
    return temp;
}

Node* create_node(int value){
    Node* temp=(Node*)malloc(sizeof(Node));
    if(temp==NULL){
        printf("A alocação do nó deu errado.");
        exit(1);
    }
    temp->value=value;
    temp->next=NULL;
    return temp;
}

bool empty(List* list){
    return list->head==NULL;
}

void push_back(List* list, int value){
    Node* temp=create_node(value);
    if(list->head==NULL){
        list->head=temp;
        return;
    }
    Node* current=list->head;
    while(current->next!=NULL)
        current=current->next;

    current->next=temp;
}

void print_list(List* list){
    Node* current=list->head;

    if(empty(list)){
        printf("Lista vazia");
        return;
    }
    printf("[");
    while(current!=NULL){
        printf("%d", current->value);
        if(current->next!=NULL){
            printf(", ");
        }
        current=current->next;
    }
    printf("]\n");
    return;
}

Node* find(List* list, int value){
    Node* current=list->head;

    if(empty(list)) return NULL;
    while(current!=NULL){
        if(current->value==value) return current;
        current=current->next;
    }
    return NULL;
}

int remove_from(List* list, int value){
    if(empty(list)) return -1;

    Node* current=list->head;
    Node* previous=NULL;

    while(current!=NULL && current->value!=value){
        previous=current;
        current=current->next;
    }
    if(current==NULL)
        return -1;

    if(previous==NULL)
        list->head=current->next;
    else
        previous->next=current->next;
    free(current);
    return 1;
}

int main(void){
    setlocale(LC_ALL, "Portuguese");
    List* list;

    list=create_list();
    int option;
    int extra, type_return;
    Node* node_return;
    while(1){
        printf("Escolha algo para fazer com a sua lista:\n");
        printf("1 para adicionar um elemento\n");
        printf("2 para remover um elemento\n");
        printf("3 para ver se um elemento está na lista\n");
        printf("4 para ver a lista\n");
        scanf("%d", &option);

        switch(option){
            case 1:
                printf("Que elemento deseja adicionar?\n");
                scanf("%d", &extra);
                push_back(list, extra);
                printf("%d adicionado!\n", extra);
                break;
            case 2:
                printf("Que elemento deseja remover?\n");
                scanf("%d", &extra);
                type_return=remove_from(list, extra);
                if(type_return==-1) printf("Esse elemento não existe na lista!\n");
                else if(type_return!=0) printf("%d removido!\n", extra);
                break;
            case 3:
                printf("Deseja ver a existência de que elemento?\n");
                scanf("%d", &extra);
                node_return=find(list, extra);
                printf("%d ", extra);
                node_return==NULL ? printf("não está na lista.\n") : printf("Está na lista!\n");
                break;
            case 4:
                printf("Lista atualmente:\n");
                print_list(list);
                break;
            default:
                printf("Não existe essa opção!\n");
                break;
        }
        printf("Pressione qualquer tecla para prosseguir:\n");
        getch();
        system("cls");
    }
}
