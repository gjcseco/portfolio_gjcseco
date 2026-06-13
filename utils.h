

#ifndef UTILS_H
#define UTILS_H


#include <stdio.h>
#include <stdlib.h>
#include "string.h"
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <signal.h>
#include <fcntl.h>
 #include <sys/select.h>
#include <pthread.h>
#include <ctype.h>


#define FIFO_SRV_MED "fifoBalcaoMed"
#define FIFO_SRV_CLI "fifoBalcaoCli"
#define FIFO_SRV_SMS "fifoBalcaoSMS"
#define FIFO_CLI "cli%s"
#define FIFO_MED "med%s"
#define FIFO_CON "con%s"

typedef struct medico medico, *pmedico;
struct medico {
    int id;
    char pid[10];
    char nome[50];
    char especialidade[20];
    int estado; //0 livre, 1 em consulta
};

typedef struct nomesEspecialidades nomesEspecialidades, *pnomesEspecialidades;

struct nomesEspecialidades {
    char nome[20];
};


typedef struct cliente cliente, *pcliente;

struct cliente {
    char pid[10];
    char nome[50];
};
//pid negativo = -1
//estaodo

typedef struct consulta consulta, *pconsulta;

struct consulta {
    int id;
    pcliente c;
    pmedico m;
    int estado; //0-chegaram, 1-em Triagem 2-pronto consulta 3-terminada
    char especialidade[40];
    int prioridade;
};

typedef struct mensagem{
    char pid[10];
    char remetente; //b ou m ou c
    char fifo_remetente[40];
    char assunto[20];
    char texto[200];
}mensagem;


typedef struct duaspalavras{
    char palavra[50];
}duaspalavras;


typedef struct {
    pthread_mutex_t *ptrinco;
    int id;
    char nome[10]; //clientes,medicos,mensagem
    int fd;
    int continua;
} TDATA;


typedef struct {
    pthread_mutex_t *ptrinco;
    int continua;
} T_DATA_FREQ;





#endif /* UTILS_H */

