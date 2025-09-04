#include <stdio.h>
#include "PROJETOPPP_MINHALISTA_H.h"
#include "string.h"

#define MAX 100
int validarHora(int hora, int minuto) ;
void somarMinutos(int* hora, int* minutos, int minutosASomar) ;
int verifica_hora_lista(int hora_inicio,int minuto_inicio,int hora,int minuto,int hora_fim,int minuto_fim);
int verifica_hora_lista_pre(int hora_inicio,int minuto_inicio,int hora_fim,int minuto_fim,int hora_inicio2,int minuto_inicio2,int hora_fim2,int minuto_fim2);
int verifica_igualdade(struct atributos a,struct atributos b);
int validarData(int dia, int mes, int ano) ;
int verificatudo(struct atributos a,struct Listaligada *lista);
int verifica_vazia(struct Listaligada *lista);
void imprime_reservas(struct Listaligada *lista);
int elemina_reserva(struct Listaligada *lista, struct atributos a) ;
void carregar_reservas(struct Listaligada *lista,char nomeArquivo[MAX]);
void repor_reserva(struct Listaligada* lista_reservas,struct atributos a,struct Listaligada *lista_pre_reservas);
int verifica_se_e_menor_hora(struct atributos a,struct atributos b);
int verifica_se_e_menor_dia(struct atributos a, struct atributos b);
void adiciona_ordenado(struct Listaligada *lista, struct atributos a);
void imprime_um_cliente(struct Listaligada *lista,char nome [100]);
void gravarListaEmArquivo(const char* nomeArquivo, struct Listaligada* lista);
void remover_primeiro_elemento(struct Listaligada *lista);


int main() {
    struct Listaligada *reservas;
    int num_convertidos;
    reservas=(struct Listaligada*) malloc(sizeof (struct Listaligada));
    reservas->start=NULL;
    struct Listaligada* pre_reservas;
    pre_reservas=(struct Listaligada*) malloc(sizeof(struct Listaligada));
    pre_reservas->start=NULL;
    struct atributos a;
    char nome_arquivo_reservas[MAX];
    char nome_arquivo_pre_reservas[MAX];
    strcpy(nome_arquivo_reservas,"C:\\Users\\guifi\\OneDrive\\Ambiente de Trabalho\\Projeto PPP\\Reservas.txt");
    strcpy(nome_arquivo_pre_reservas,"C:\\Users\\guifi\\OneDrive\\Ambiente de Trabalho\\Projeto PPP\\Pre-reservas.txt");
    char nome_cliente[MAX];
    char string[MAX];
    char reserva[MAX];
    carregar_reservas(reservas,nome_arquivo_reservas);
    carregar_reservas(pre_reservas,nome_arquivo_pre_reservas);
    while (strncmp(string,"SAIR",4)!=0) {
        printf("digite o que deseja fazer:\nadicionar\nlistar\nlistar um cliente\ncancelar reserva\ncancelar pre-reserva\nrealizar\ngravar\nSAIR\n");
        fgets(string, MAX, stdin);
        string[strcspn(string, "\r\n")] = '\0';
        if (strcmp(string, "adicionar") == 0) {
            printf("digite o tipo de reserva:reserva/pre-reserva\n");
            scanf("%s", reserva);
            getchar();
            if (strcmp(reserva, "reserva") == 0) {
                printf("digite o nome do usuario:\n");
                fgets(a.nome, MAX, stdin);
                do {
                    printf("Digite o dia, mes e ano (no formato dd mm aaaa): ");
                    num_convertidos = scanf("%d %d %d", &a.d.dia, &a.d.mes, &a.d.ano);

                    // Limpar o buffer do teclado para evitar problemas em leituras futuras
                    int c;
                    while ((c = getchar()) != '\n' && c != EOF);

                    if (num_convertidos != 3) {
                        printf("Entrada invalida. Por favor, tente novamente.\n");
                    }
                } while (num_convertidos != 3);

                do {
                    printf("Digite a hora de início (no formato hh mm): ");
                    num_convertidos = scanf("%d %d", &a.hora_inicio.hora, &a.hora_inicio.minutos);

                    // Limpar o buffer do teclado para evitar problemas em leituras futuras
                    int c;
                    while ((c = getchar()) != '\n' && c != EOF);

                    if (num_convertidos != 2) {
                        printf("Entrada invalida. Por favor, tente novamente.\n");
                    }
                } while (num_convertidos != 2);
                printf("digite o tipo de servico\n");
                fgets(a.tipodeservico, MAX, stdin);
                a.tipodeservico[strcspn(a.tipodeservico, "\r\n")] = '\0';
                a.hora_fim = a.hora_inicio;
                if (strcmp(a.tipodeservico, "lavagem") == 0) {
                    somarMinutos(&a.hora_fim.hora, &a.hora_fim.minutos, 30);
                    if (validarHora(a.hora_fim.hora, a.hora_fim.minutos) == 0) {
                        printf("nao se consegue marcar pois excede a hora de trabalho");
                    }else if(verificatudo(a,reservas)==0){
                        printf("dados incorretos\n");
                    }
                    else{adiciona_ordenado(reservas, a);}
                }
                else if (strcmp(a.tipodeservico, "manutencao") == 0) {
                    somarMinutos(&a.hora_fim.hora, &a.hora_fim.minutos, 60);
                    if (validarHora(a.hora_fim.hora, a.hora_fim.minutos) == 0) {
                        printf("nao se consegue marcar pois excede a hora de trabalho\n");
                    } else if (verificatudo(a, reservas) == 0){
                        printf("dados incorretos\n");
                    }
                    else{adiciona_ordenado(reservas, a);}
                }
                else{
                    printf("digitou mal o servico\n");
                }
            } else if (strcmp(reserva, "pre-reserva") == 0) {

                printf("digite o nome do usuario:\n");
                fgets(a.nome, MAX, stdin);
                do {
                    printf("Digite o dia, mes e ano (no formato dd mm aaaa): ");
                    num_convertidos = scanf("%d %d %d", &a.d.dia, &a.d.mes, &a.d.ano);

                    // Limpar o buffer do teclado para evitar problemas em leituras futuras
                    int c;
                    while ((c = getchar()) != '\n' && c != EOF);

                    if (num_convertidos != 3) {
                        printf("Entrada invalida. Por favor, tente novamente.\n");
                    }
                } while (num_convertidos != 3);

                do {
                    printf("Digite a hora de inicio (no formato hh mm): ");
                    num_convertidos = scanf("%d %d", &a.hora_inicio.hora, &a.hora_inicio.minutos);

                    // Limpar o buffer do teclado para evitar problemas em leituras futuras
                    int c;
                    while ((c = getchar()) != '\n' && c != EOF);

                    if (num_convertidos != 2) {
                        printf("Entrada invalida. Por favor, tente novamente.\n");
                    }
                } while (num_convertidos != 2);
                printf("digite o tipo de servico\n");
                fgets(a.tipodeservico, MAX, stdin);
                a.tipodeservico[strcspn(a.tipodeservico, "\r\n")] = '\0';
                a.hora_fim = a.hora_inicio;
                if (strcmp(a.tipodeservico, "lavagem") == 0) {
                    somarMinutos(&a.hora_fim.hora, &a.hora_fim.minutos, 30);
                    if (validarHora(a.hora_fim.hora, a.hora_fim.minutos) == 0) {
                        printf("nao se consegue marcar pois excede a hora de trabalho");
                    } else if (verificatudo(a, pre_reservas) == 0) {
                        printf("dados incorretos\n");
                    } else { adiciona_ordenado(pre_reservas, a); }
                } else if (strcmp(a.tipodeservico, "manutencao") == 0) {
                    somarMinutos(&a.hora_fim.hora, &a.hora_fim.minutos, 60);
                    if (validarHora(a.hora_fim.hora, a.hora_fim.minutos) == 0) {
                        printf("nao se consegue marcar pois excede a hora de trabalho\n");
                    } else if (verificatudo(a, pre_reservas) == 0) {
                        printf("dados incorretos\n");
                    } else { adiciona_ordenado(pre_reservas, a); }
                } else {
                    printf("digitou mal o servico\n");
                }
            }

            else {
                printf("erro no tipo de reserva\n");
            }
        }
        if (strcmp(string, "listar") == 0) {
            printf("------------------------------------------------------------\n");
            printf("RESERVAS\n");
            imprime_reservas(reservas);
            printf("PRERESERVAS\n");
            imprime_reservas(pre_reservas);
        }
        if (strcmp(string, "listar um cliente") == 0) {
            printf("digite o nome do cliente:\n");
            fgets(nome_cliente,MAX,stdin);
            nome_cliente[strcspn(nome_cliente, "\r\n")] = '\0';
            printf("%s\n",nome_cliente);
            printf("------------------------------------------------------------\n");
            printf("RESERVAS\n");
            imprime_um_cliente(reservas,nome_cliente);
            printf("PRERESERVAS\n");
            imprime_um_cliente(pre_reservas,nome_cliente);
        }
        if (strcmp(string, "realizar") == 0) {
            remover_primeiro_elemento(reservas);
        }
        if (strcmp(string, "cancelar reserva") == 0) {
            do {
                printf("Digite o dia, mes e ano (no formato dd mm aaaa): ");
                num_convertidos = scanf("%d %d %d", &a.d.dia, &a.d.mes, &a.d.ano);

                // Limpar o buffer do teclado para evitar problemas em leituras futuras
                int c;
                while ((c = getchar()) != '\n' && c != EOF);

                if (num_convertidos != 3) {
                    printf("Entrada inválida. Por favor, tente novamente.\n");
                }
            } while (num_convertidos != 3);

            do {
                printf("Digite a hora de inicio (no formato hh mm): ");
                num_convertidos = scanf("%d %d", &a.hora_inicio.hora, &a.hora_inicio.minutos);

                // Limpar o buffer do teclado para evitar problemas em leituras futuras
                int c;
                while ((c = getchar()) != '\n' && c != EOF);

                if (num_convertidos != 2) {
                    printf("Entrada invalida. Por favor, tente novamente.\n");
                }
            } while (num_convertidos != 2);
            if(elemina_reserva(reservas, a)==0)
                printf("erro a eleminar a reserva\n");
            else {
                printf("eleminado com sucesso\n");
                repor_reserva(reservas, a, pre_reservas);
            }
        }
        if (strcmp(string, "cancelar pre-reserva") == 0) {
            do {
                printf("Digite o dia, mês e ano (no formato dd mm aaaa): ");
                num_convertidos = scanf("%d %d %d", &a.d.dia, &a.d.mes, &a.d.ano);

                // Limpar o buffer do teclado para evitar problemas em leituras futuras
                int c;
                while ((c = getchar()) != '\n' && c != EOF);

                if (num_convertidos != 3) {
                    printf("Entrada inválida. Por favor, tente novamente.\n");
                }
            } while (num_convertidos != 3);

            do {
                printf("Digite a hora de início (no formato hh mm): ");
                num_convertidos = scanf("%d %d", &a.hora_inicio.hora, &a.hora_inicio.minutos);

                // Limpar o buffer do teclado para evitar problemas em leituras futuras
                int c;
                while ((c = getchar()) != '\n' && c != EOF);

                if (num_convertidos != 2) {
                    printf("Entrada inválida. Por favor, tente novamente.\n");
                }
            } while (num_convertidos != 2);
            if(elemina_reserva(pre_reservas, a)==0)
                printf("erro a cancelar reserva");

        }
        if (strcmp(string, "gravar") == 0) {
            gravarListaEmArquivo(nome_arquivo_reservas,reservas);
            gravarListaEmArquivo(nome_arquivo_pre_reservas,pre_reservas);
        }
    }
    free(reservas);
    free(pre_reservas);
    return 0;
}
int validarHora(int hora, int minuto) {
    if (hora >= 8 && hora <= 18 && minuto >= 0 && minuto <= 59) {
        return 1; // Hora válida
    } else {
        return 0; // Hora inválida
    }
}
void somarMinutos(int* hora, int* minutos, int minutosASomar) {
    *minutos += minutosASomar;
    *hora += *minutos / 60;
    *minutos %= 60;
    *hora %= 24;
}
int verifica_hora_lista(int hora_inicio,int minuto_inicio,int hora,int minuto,int hora_fim,int minuto_fim){
    int totalmin_inicial=hora_inicio*60+minuto_inicio;
    int totalmin_final=hora_fim*60+minuto_fim;
    int totalmin=hora*60+minuto;
    if (totalmin>totalmin_inicial && totalmin<totalmin_final){
        printf("tem uma marcacao no mesmo horario\n");
        return 0;
    }
    else return 1;
}
int verifica_hora_lista_pre(int hora_inicio,int minuto_inicio,int hora_fim,int minuto_fim,int hora_inicio2,int minuto_inicio2,int hora_fim2,int minuto_fim2){
    int totalmin_inicial=hora_inicio*60+minuto_inicio;
    int totalmin_final=hora_fim*60+minuto_fim;
    int totalmin_inicial2=hora_inicio2*60+minuto_inicio2;
    int totalmin_final2=hora_fim2*60+minuto_fim2;

    if (totalmin_inicial2>=totalmin_inicial && totalmin_final2<=totalmin_final){
        return 1;
    }
    else return 0;
}
int verifica_igualdade(struct atributos a,struct atributos b){
    if (a.d.dia==b.d.dia && a.d.mes==b.d.mes && a.d.ano==b.d.ano && a.hora_inicio.hora==b.hora_inicio.hora && a.hora_inicio.minutos==b.hora_inicio.minutos){
        return 0;
    }
    else return 1;
}
int validarData(int dia, int mes, int ano) {
    if (ano < 0) {
        return 0; // Ano inválido
    }

    if (mes < 1 || mes > 12) {
        return 0; // Mês inválido
    }

    int diasNoMes;

    if (mes == 2) {
        // Verificar se é um ano bissexto
        if ((ano % 4 == 0 && ano % 100 != 0) || ano % 400 == 0) {
            diasNoMes = 29; // Fevereiro em um ano bissexto tem 29 dias
        } else {
            diasNoMes = 28; // Fevereiro em um ano não bissexto tem 28 dias
        }
    } else if (mes == 4 || mes == 6 || mes == 9 || mes == 11) {
        diasNoMes = 30; // Meses com 30 dias
    } else {
        diasNoMes = 31; // Meses com 31 dias
    }

    if (dia < 1 || dia > diasNoMes) {
        return 0; // Dia inválido
    }

    return 1; // Data válida
}
int verificatudo(struct atributos a,struct Listaligada *lista){

    if (strcmp(a.tipodeservico,"lavagem")!=0 && strcmp(a.tipodeservico,"manutencao")!=0) {
        printf("erro a digitar o tipo de servico");
        return 0;
    }
    if (validarData(a.d.dia,a.d.mes,a.d.ano)==0){
        printf("erro na data");
        return 0;
    }
    if(validarHora(a.hora_inicio.hora,a.hora_inicio.minutos)==0){
        printf("erro na hora");
        return 0;}
    struct noLista* percorre=lista->start;
    while(percorre!=NULL){
        if (percorre->variaveis.d.dia==a.d.dia && percorre->variaveis.d.mes==a.d.mes &&percorre->variaveis.d.ano==a.d.ano){
            if (verifica_hora_lista(percorre->variaveis.hora_inicio.hora,percorre->variaveis.hora_inicio.minutos,a.hora_inicio.hora,a.hora_inicio.minutos,percorre->variaveis.hora_fim.hora,percorre->variaveis.hora_fim.minutos)==0){
                return 0;
            }
        }
        percorre=percorre->prox;
    }
    return 1;
}
int verifica_vazia(struct Listaligada *lista){
    if (lista->start==NULL)
        return 0;
    else
        return 1;
}
void imprime_reservas(struct Listaligada *lista){
    struct noLista* percorre;
    percorre=lista->start;
    while(percorre!=NULL){
        printf("--------------------------------------------------------------------------------\n");
        printf("nome:%s\ntipo de servico:%s\nhora:%d/%d\ndia:%d/%d/%d\n",percorre->variaveis.nome,percorre->variaveis.tipodeservico,percorre->variaveis.hora_inicio.hora,percorre->variaveis.hora_inicio.minutos,percorre->variaveis.d.dia,percorre->variaveis.d.mes,percorre->variaveis.d.ano);
        printf("--------------------------------------------------------------------------------\n");
        percorre=percorre->prox;
    }
}
void imprime_um_cliente(struct Listaligada* lista,char nome [100]) {
    struct noLista* percorre = lista->start;
    struct noLista* ultimo = NULL;
    // Encontrar o último nó da lista
    while (percorre != NULL) {
        ultimo = percorre;
        percorre = percorre->prox;
    }
    percorre = ultimo;
    while (percorre != NULL) {
        if (strcmp(percorre->variaveis.nome,nome)==0) {
            printf("--------------------------------------------------------------------------------\n");
            printf("nome:%s\ntipo de servico:%s\nhora:%d/%d\ndia:%d/%d/%d\n",
                   percorre->variaveis.nome, percorre->variaveis.tipodeservico,
                   percorre->variaveis.hora_inicio.hora, percorre->variaveis.hora_inicio.minutos,
                   percorre->variaveis.d.dia, percorre->variaveis.d.mes, percorre->variaveis.d.ano);
            printf("--------------------------------------------------------------------------------\n");
        }
        if (percorre==lista->start){
            break;
        }

        percorre = percorre->anterior;
    }

}
void remover_primeiro_elemento(struct Listaligada *lista) {
    if (verifica_vazia(lista) == 0) {
        // A lista está vazia, não há elementos para remover
        return;
    }

    struct noLista *primeiro = lista->start;
    lista->start = primeiro->prox;

    if (lista->start != NULL) {
        lista->start->anterior = NULL;
    }

    free(primeiro);
}

int elemina_reserva(struct Listaligada *lista, struct atributos a) {
    struct noLista* percorre = lista->start;
    struct noLista* anterior = NULL;

    while (percorre != NULL) {
        struct atributos b = percorre->variaveis;
        if (verifica_igualdade(a, b) == 0) {
            if (anterior == NULL) {
                lista->start = percorre->prox;
            } else {
                anterior->prox = percorre->prox;
            }

            return 1;

        }
        anterior = percorre;
        percorre = percorre->prox;
    }
    return 0;
}
int verifica_hora_menor(struct atributos a, struct atributos b){

}
int verifica_se_e_menor_hora(struct atributos a, struct atributos b) {
    if (a.hora_inicio.hora < b.hora_inicio.hora) {
        return 1;
    } else if (a.hora_inicio.hora == b.hora_inicio.hora && a.hora_inicio.minutos < b.hora_inicio.minutos) {
        return 1;
    } else {
        return 0;
    }
}
int verifica_se_e_menor_dia(struct atributos a, struct atributos b) {
    if (a.d.ano < b.d.ano) {
        return 1;
    } else if (a.d.ano == b.d.ano && a.d.mes < b.d.mes) {
        return 1;
    } else if (a.d.ano == b.d.ano && a.d.mes == b.d.mes && a.d.dia < b.d.dia) {
        return 1;
    } else if(a.d.ano == b.d.ano && a.d.mes == b.d.mes && a.d.dia == b.d.dia&&verifica_se_e_menor_hora(a,b)==1) {
        return 1;
    }
    else return 0;
}
int compara_ordena_crescente(struct atributos a, struct atributos na_lista1, struct atributos na_lista2) {

    if (verifica_se_e_menor_dia(na_lista1, a) && verifica_se_e_menor_dia(a, na_lista2)) {
        return 1;
    } else {
        return 0;
    }
}
void adiciona_ordenado(struct Listaligada* lista, struct atributos a) {
    struct noLista* new = (struct noLista*)malloc(sizeof(struct noLista));
    if (new == NULL) {
        // Lidar com falha na alocação de memória
        printf("Erro ao alocar memória para o novo nó.\n");
        return;
    }
    new->variaveis = a;
    new->prox = NULL;

    if (verifica_vazia(lista) == 0) {
        lista->start = new;
    } else {
        struct noLista* percorre = lista->start;
        struct noLista* anterior = NULL;

        while (percorre != NULL) {
            if (anterior == NULL && verifica_se_e_menor_dia(a, percorre->variaveis) == 1) {
                new->prox = percorre;
                lista->start = new;
                percorre->anterior = new;
                break;
            }
            if (anterior != NULL && compara_ordena_crescente(a, anterior->variaveis, percorre->variaveis) == 1) {
                new->prox = percorre;
                anterior->prox = new;
                new->anterior = anterior;
                percorre->anterior = new;
                break;
            }
            anterior = percorre;
            percorre = percorre->prox;
        }
        if (percorre == NULL) {
            anterior->prox = new;
            new->anterior = anterior;
        }
    }
}
void carregar_reservas(struct Listaligada *lista,char nomeArquivo[MAX]){
    FILE* arquivo = fopen(nomeArquivo, "r");
    struct atributos a;
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo.\n");
        return;
    }

    char linha[MAX];
    while (fgets(linha, MAX, arquivo) != NULL) {
        // Extrair informações da linha e adicionar na lista
        char* token = strtok(linha, ";");
        strcpy(a.nome,token);
        token = strtok(NULL, ";");
        strcpy(a.tipodeservico,token);
        token = strtok(NULL, ";");
        a.d.dia = atoi(token);
        token = strtok(NULL, ";");
        a.d.mes = atoi(token);
        token = strtok(NULL, ";");
        a.d.ano = atoi(token);
        token = strtok(NULL, ";");
        a.hora_inicio.hora = atoi(token);
        token = strtok(NULL, ";");
        a.hora_inicio.minutos = atoi(token);
        token = strtok(NULL, ";");
        a.hora_fim.hora=atoi(token);
        token = strtok(NULL, ";");
        a.hora_fim.minutos=atoi(token);
        adiciona_ordenado(lista,a);
    }
    fclose(arquivo);
}
void gravarListaEmArquivo(const char* nomeArquivo, struct Listaligada* lista) {
    FILE* arquivo = fopen(nomeArquivo, "w");
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo.\n");
        return;
    }
    struct noLista* ponteiro = lista->start;
    while (ponteiro != NULL) {
        fprintf(arquivo, "%s;%s;%d;%d;%d;%d;%d;%d;%d\n", ponteiro->variaveis.nome, ponteiro->variaveis.tipodeservico, ponteiro->variaveis.d.dia,ponteiro->variaveis.d.mes,ponteiro->variaveis.d.ano,ponteiro->variaveis.hora_inicio.hora,ponteiro->variaveis.hora_inicio.minutos,ponteiro->variaveis.hora_fim.hora,ponteiro->variaveis.hora_fim.minutos);
        ponteiro = ponteiro->prox;
    }

    fclose(arquivo);
}
void repor_reserva(struct Listaligada* lista_reservas,struct atributos a,struct Listaligada *lista_pre_reservas){
    struct noLista* percorre=lista_pre_reservas->start;
    while(percorre!=NULL){
        if(verifica_hora_lista_pre(percorre->variaveis.hora_inicio.hora,percorre->variaveis.hora_inicio.minutos,percorre->variaveis.hora_fim.hora,percorre->variaveis.hora_fim.minutos,a.hora_inicio.hora,a.hora_inicio.hora,a.hora_fim.hora,a.hora_fim.minutos)==1){
            a=percorre->variaveis;
            a.hora_inicio=a.hora_fim;
            if (strcmp(a.tipodeservico,"lavagem")==0){
                somarMinutos(&a.hora_fim.hora,&a.hora_fim.minutos,30);
                if (validarHora(a.hora_fim.hora,a.hora_fim.minutos)==0){
                    printf("nao se consegue marcar pois excede a hora de trabalho");
                    break;
                }
            }
            if (strcmp(a.tipodeservico,"manutencao")==0){
                somarMinutos(&a.hora_fim.hora,&a.hora_fim.minutos,60);
                if (validarHora(a.hora_fim.hora,a.hora_fim.minutos)==0){
                    printf("nao se consegue marcar pois excede a hora de trabalho\n");
                    break;
                }
            }
            adiciona_ordenado(lista_reservas,a);
            elemina_reserva(lista_pre_reservas,percorre->variaveis);
            break;
        }
        percorre=percorre->prox;
    }

}


