//
// Created by guifi on 29/05/2023.
//

#ifndef PROJETOPPP_MINHALISTA_H
#define MAX 100
#include "stdlib.h"
#define PROJETOPPP_MINHALISTA_H
struct horario{
    int minutos;
    int hora;
};
struct data{
    int dia;
    int mes;
    int ano;
};
struct atributos{
    char nome[MAX];
    struct data d;
    struct horario hora_inicio;
    struct horario hora_fim;
    char tipodeservico[MAX];
};
typedef struct noLista{
    struct atributos variaveis;
    struct noLista* prox;
    struct noLista *anterior;
}typedef_noLista;
struct Listaligada{
    struct noLista *start;
};

#endif //PROJETOPPP_MINHALISTA_H