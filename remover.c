#include <stdio.h>
#include <stdlib.h>

typedef struct no
{
    int cod;
    struct no *esq;
    struct no *dir;
} NO;

NO *raiz = NULL;
int tam = 0;

NO *buscar(int cod, NO *aux)
{
    if (aux == NULL)
    {
        return NULL;
    }
    else if (aux->cod == cod)
    {
        return aux;
    }
    else if (cod < aux->cod)
    { 

        if (aux->esq != NULL)
        {
            return buscar(cod, aux->esq);
        }
        else
        {
            return aux;
        }
    }
    else
    { 

        if (aux->dir != NULL)
        {
            return buscar(cod, aux->dir);
        }
        else
        {
            return aux;
        }
    }
}

NO *remover(int cod, NO *aux)
{

    if (aux == NULL) //arvore vazia
    {
        return NULL;
    } 

    if (cod < aux->cod) //busca na esquerda
    {
        aux->esq = remover(cod, aux->esq);
    }
    else if (cod > aux->cod) //busca na direita
    {
        aux->dir = remover(cod, aux->dir);
    }
    else // achou
    {
        //No sem filhos
        if (aux->esq == NULL && aux->dir == NULL)
        {
            free(aux);
            return NULL;
        }
        //No com 1 filho na direita
        else if (aux->esq == NULL)
        {
            NO *filho = aux->dir;
            free(aux);
            return filho;
        }
        //No com 1 filho na esquerda
        else if (aux->dir == NULL)
        {
            NO *filho = aux->esq;
            free(aux);
            return filho;
        }
        //No com 2 filhos
        else
        {
            NO *prox = aux->dir;
            while (prox->esq != NULL)
            {
                prox = prox->esq;
            }

            aux->cod = prox->cod;
            aux->dir = remover(prox->cod, aux->dir);
        }
    }

    return aux;
}

void add(int cod)
{
    NO *aux = buscar(cod, raiz);

    if (aux != NULL && aux->cod == cod)
    {
       
    }
    else
    {

        NO *novo = malloc(sizeof(NO));
        novo->cod = cod;
        novo->esq = NULL;
        novo->dir = NULL;

        if (aux == NULL)
        {
            raiz = novo;
        }
        else
        { 
            if (cod < aux->cod)
            {
                aux->esq = novo;
            }
            else
            {
                aux->dir = novo;
            }
        }
    }
}

void pos(NO *aux)
{

    if(aux == NULL){
        printf("Arvore vazia\n");
        return;
    }
    
    printf("Cod: %d\n", aux->cod);
    if (aux->esq != NULL)
    {
        pos(aux->esq);
    }

    if (aux->dir != NULL)
    {
        pos(aux->dir);
    }
}

int main()
{

    //removendo de uma arvore vazia
    printf("Removendo uma arvore vazia\n");
    raiz = remover(25, raiz);
    pos(raiz);
    printf("\n");

    //removendo de uma arvore com 1 no
    raiz = NULL;
    add(75);
    pos(raiz);
    printf("Removendo o 75\n");
    raiz = remover(75,raiz);
    pos(raiz);
    printf("\n");
    

    //removendo o no sem filho
    raiz = NULL;
    add(50);
    add(30);
    add(70);
    add(20);
    add(40);
    add(60);
    add(80);
    add(65);
    printf("Removendo uma folha sem filho (20)\n");
    raiz = remover(20, raiz);
    pos(raiz);
    printf("\n");

    //removendo o no com so 1 filho
    raiz = NULL;
    add(50);
    add(30);
    add(70);
    add(20);
    add(40);
    add(60);
    add(80);
    add(65);
    printf("Removendo o no com um filho (60)\n");
    raiz = remover(60, raiz);
    pos(raiz);
    printf("\n");

    //removendo a raiz (2 filhos)
    raiz = NULL;
    add(50);
    add(30);
    add(70);
    add(20);
    add(40);
    add(60);
    add(80);
    add(65);
    printf("Removendo o no com dois filhos (50)\n");
    raiz = remover(50, raiz);
    pos(raiz);
    printf("\n");

    //removendo um valor que não existe (o 99)
    raiz = NULL;
    add(50);
    add(30);
    add(70);
    add(20);
    add(40);
    add(60);
    add(80);
    add(65);
    printf("Removendo um valor que nao existe\n");
    raiz = remover(99, raiz);
    pos(raiz);
    

    return 0;
}