#include "../include/common.h"
#include "../include/balcao.h"
#include "../include/ipc_utils.h"
#include "../include/signals.h"
#include "../include/string_utils.h"
#include "../include/error.h"

#define NUM_SPECIALTIES 5


int max_clients = 0;
int max_doctors = 0;
Doctor *doctors = NULL;
int total_doctors = 0;
Consultation *consultations = NULL;
int total_consultations = 0;
Client *clients = NULL;
int accumulated_doctors = 0;
int accumulated_clients = 0;

int class_to_balcao[2];
int balcao_to_class[2];

int *doctor_pids = NULL;

int doctor_presence_timeout = 30;

pthread_mutex_t mutex_balcao; 

void delete_all_fifos(void) {
    fifo_delete(FIFO_SERVER_DOCTOR);
    fifo_delete(FIFO_SERVER_CLIENT);
    fifo_delete(FIFO_SERVER_MSG);
}

static int allocate_doctors(void) {
    doctors = malloc(sizeof(Doctor) * max_doctors);
    if (doctors == NULL) {
        print_error("Memory", "Failed to allocate doctor array");
        return ERR_MALLOC;
    }
    return SUCCESS;
}

static int allocate_doctor_pids(void) {
    doctor_pids = malloc(sizeof(int) * max_doctors);
    if (doctor_pids == NULL) {
        print_error("Memory", "Failed to allocate doctor PID array");
        return ERR_MALLOC;
    }
    return SUCCESS;
}

static int allocate_clients(void) {
    clients = malloc(sizeof(Client) * max_clients);
    if (clients == NULL) {
        print_error("Memory", "Failed to allocate client array");
        return ERR_MALLOC;
    }
    return SUCCESS;
}

static int allocate_consultations(void) {
    consultations = malloc(sizeof(Consultation) * max_clients);
    if (consultations == NULL) {
        print_error("Memory", "Failed to allocate consultation array");
        return ERR_MALLOC;
    }
    return SUCCESS;
}

static void display_waiting_doctor_pids(void) {
    printf("\tWaiting for presence signals from doctors:\n");
    for (int i = 0; i < total_doctors; i++) {
        printf("\t - [%d]\n", doctor_pids[i]);
    }
}

void addMedico(medico aux) {

    if (totalMed == MAXMEDICOS) {
        printf("\t\t!MAXMEDICOS: [%d] alcancado!\n", totalMed);
        printf("\t[FIM addMedicos]\n\n");
    }


    pmed[totalMed].id = insAcumuladaMedicos + 1;

    strcpy(pmed[totalMed].nome, aux.nome);
    strcpy(pmed[totalMed].especialidade, aux.especialidade);

    pmed[totalMed].estado = 0;
    strcpy(pmed[totalMed].especialidade, aux.especialidade);

    strcpy(pmed[totalMed].pid, aux.pid);



    printf("\t[MEDICALso] ESPECIALISTAS [%d acumulados]\n", insAcumuladaMedicos + 1);
    printf("\tTotal: [%d]\n", totalMed + 1);
    printf("\t[%s] Chegou o/a especialista %s [%s].\n", pmed[totalMed].pid, pmed[totalMed].nome, pmed[totalMed].especialidade);
    printf("\t- - - - - - -\n\n");

    totalMed++;
    insAcumuladaMedicos++;

}

void alocMaxConsultas() {
    //  printf("DEBUG Maxclientes = %d\n", MAXCLIENTES);

    pcons = malloc(sizeof (consulta)*(MAXCLIENTES));
    if (pcons == NULL) {
        printf("Erro ao alocar alocMaxConsultas\n");
    }

}

void mostrarOpcoes() {


    printf("\n[%d] Introduza um comando:\n", getpid());
    printf("> utentes [lista os utentes]\n");
    printf("> especialistas [lista especialistas]\n");
    printf("> delut X [Eliminar utente]\n");
    printf("> delesp X [Eliminar medico]\n");
    printf("> freq X [Altera frequencia de envio de info]\n");
    printf("> encerra [para desligar o sistema]\n\n");

}

//especialistas

void mostraEspecialistas() {
    int i, j, flag = 0, entrou = 0;
    printf("\t______________________________________\n\n");
    printf("\t[MEDICALso] ESPECIALISTAS [%d acumulados]\n", insAcumuladaMedicos);
    printf("\tTotal [%d]\n", totalMed);

    if (totalMed != 0) {
        printf("\t___________\n");

        printf("\n\t[Em ESPERA]\n");
        for (i = 0; i < totalMed; i++) {
            if (pmed[i].estado == 0) {
                flag = 1;
                printf("\t > [%d] %s 'med%s' %s\n", pmed[i].id, pmed[i].nome, pmed[i].pid, pmed[i].especialidade);
            }
        }
        if (!flag)
            printf("\t(vazio)\n");

        printf("\n\t[Em CONSULTA]\n");
        for (i = 0; i < totalMed; i++) {
            flag = 0;
            if (pmed[i].estado == 1) {
                entrou = 1;
                printf("\t > [%d] %s 'med%s' %s ", pmed[i].id, pmed[i].nome, pmed[i].pid, pmed[i].especialidade);
                for (j = 0; j < totalCons && flag == 0; j++) {
                    if (strcmp(pmed[i].pid, pcons[j].m->pid) == 0) {
                        printf("em consulta com utente '%s'\n", pcons[j].c->nome);
                        flag = 1;
                    }
                }
            }
        }
        if (!entrou)
            printf("\t(vazio)\n");

    }
    printf("\t- - - - - - -\n\n");
}

void valorVA() {
    int valor;
    char * res;

    //CLIENTES
    res = getenv("MAXCLIENTES");
    if (res == NULL) {
        res = getenv("MAXMEDICOS");
        if (res == NULL) {
            printf("Variaveis de ambiente 'MAXCLIENTES' e 'MAXMEDICOS' em falta!\n");
            printf("Introduza os seguintes comandos na linha de comandos: \n");
            printf("\texport MAXCLIENTES=10\n");
            printf("\texport MAXMEDICOS=10\n");
            exit(0);
        } else {
            printf("Variaveis de ambiente 'MAXCLIENTES' em falta!\n");
            printf("Introduza os seguintes comandos na linha de comandos: \n");
            printf("/t-> [export MAXCLIENTES=10]\n");
            exit(0);
        }
    } else {
        sscanf(res, "%d", &valor);
        //MEDICOS
        MAXCLIENTES = valor;
        res = getenv("MAXMEDICOS");
        if (res == NULL) {
            printf("Variaveis de ambiente 'MAXMEDICOS' em falta!\n");
            printf("Introduza os seguintes comandos na linha de comandos: \n");
            printf("/t-> [export MAXMEDICOS=10]\n");
            exit(0);
        } else {
            sscanf(res, "%d", &valor);
            MAXMEDICOS = valor;
        }
    }
}

void tratarFifo() {
    //printf("mekie\n");
    if (access(FIFO_SRV_CLI, F_OK) != 0)
        mkfifo(FIFO_SRV_CLI, 0600);
    else {
        fprintf(stderr, "So pode ter um balcao em funcionamento\n");
        exit(0);
    }

    if (access(FIFO_SRV_MED, F_OK) != 0)
        mkfifo(FIFO_SRV_MED, 0600);
    else {
        fprintf(stderr, "So pode ter um balcao em funcionamento\n");
        exit(0);
    }

    if (access(FIFO_SRV_SMS, F_OK) != 0)
        mkfifo(FIFO_SRV_SMS, 0600);
    else {
        fprintf(stderr, "So pode ter um balcao em funcionamento\n");
        exit(0);
    }
}

void clientesEntradas(cliente cli) {

    pcli [insAcumuladaClientes] = cli;
    insAcumuladaClientes++;
    // printf("\n\t%dº a chegar a MEDICALso\n", insAcumuladaClientes);

}

void addClientes_Medicalso() {

    // printf("DEBUG total consulta = %d \n\n",*totalConsulta);

    pcons[totalCons].id = insAcumuladaClientes;
    pcons[totalCons].estado = 1;
    //isto é: o ultimo a ser admitido entra na consulta. 
    pcons[totalCons].c = &pcli[insAcumuladaClientes - 1];
    pcons[totalCons].m = NULL;
    strcpy(pcons[totalCons].especialidade, "");
    pcons[totalCons].prioridade = 0;

    printf("\t[MEDICALso] UTENTES [%d acumulados]\n", insAcumuladaClientes);
    printf("\tTotal: [%d]\n", totalCons + 1);
    printf("\t[%s] O/A utente %s foi registado/a com sucesso.\n", pcons[totalCons].c->pid, pcons[totalCons].c->nome);

    totalCons++;


}

int contarEsperaConsEspecialidade(char * nomeEsp) {
    int i;
    int conta = 0;
    for (i = 0; i < totalCons; i++)
        if (strcmp(pcons[i].especialidade, nomeEsp) == 0 && pcons[i].estado == 2)
            conta++;
    return conta;
}

void mostraUtentes(pnomesEspecialidades nEsp, int tam) {
    //utentes
    int i, j, flag = 0;
    int contaDesistentes = 0;
    int contaConsultasZeros = 0;


    printf("\t______________________________________\n\n");
    printf("\t[MEDICALso] UTENTES [%d acumulados]\n", insAcumuladaClientes);
    printf("\tTotal [%d]\n", totalCons);




    //0-sem triagem efetuada, 1-Triagem feita 2-Em consulta 3-terminada
    if (totalCons != 0) {
        printf("\t___________\n");
        // printf("\tUtentes [%d]\n", total);
        printf("\n\t[Em TRIAGEM]\n");
        for (i = 0; i < totalCons; i++) {
            if (pcons[i].estado == 1) {
                flag = 1;
                printf("\t >[%d] %s \n", pcons[i].id, pcons[i].c->nome);
            }
        }
        if (!flag)
            printf("\t(vazio)\n");

        flag = 0;


        printf("\n\t[A AGUARDAR consulta]\n");
        for (j = 0; j < tam; j++) {
            if (contarEsperaConsEspecialidade(nEsp[j].nome) > 0) {
                printf("\t'%s'\n", nEsp[j].nome);

                for (i = 0; i < totalCons; i++) {
                    if (pcons[i].estado == 2 && strcmp(pcons[i].especialidade, nEsp[j].nome) == 0) {
                        flag = 1;
                        printf("\t >[%d] %s em espera de '%s' [prioridade %d]\n", pcons[i].id, pcons[i].c->nome, pcons[i].especialidade, pcons[i].prioridade);

                    }
                }

                if (!flag)
                    printf("\t(vazio)\n\n");
                flag = 0;
            } else {
                contaConsultasZeros++;
            }
            if (contaConsultasZeros == tam) {
                printf("\t(vazio)\n");
            }
        }

        printf("\n\t[EM CONSULTA]\n");
        for (i = 0; i < totalCons; i++) {
            if (pcons[i].estado == 3) {
                flag = 1;
                printf("\t >[%d] %s em consulta com medico/a %s [%s]\n", pcons[i].id, pcons[i].c->nome, pcons[i].m->nome, pcons[i].m->especialidade);
            }
        }
        if (!flag)
            printf("\t(vazio)\n");
        flag = 0;



    }

    if (insAcumuladaClientes != totalCons) {
        printf("\n\t[ja SAIRAM]\n");
        for (i = 0; i < insAcumuladaClientes; i++) {
            flag = 0;
            for (j = 0; j < totalCons && flag == 0; j++) {
                if (strcmp(pcli[i].pid, pcons[j].c->pid) == 0)
                    flag = 1;
            }
            if (flag == 0) {
                printf("\t >%s[%s]\n", pcli[i].nome, pcli[i].pid);
                contaDesistentes++;
            }
        }

        if (contaDesistentes == 0)
            printf("\t(vazio)\n");
    }


    printf("\t- - - - - - -\n\n");
}





// deteta que há gente habilitada para CONSULTA

int atendimentoConsulta() {
    int i;
    for (i = 0; i < totalCons; i++)
        if (pcons[i].estado == 2) {
            return i;
        }
    return -1;
}

void atribuirMedico() {
    int prioridade, i, j, tot_prioridades = 3, flag = 0;
    int fd_escrita_medico, fd_escrita_cliente, num;
    char fifom[40], fifoc[40];
    cliente aux_c;
    mensagem msg;

    //atendimentoConsulta é executada antes e só entra aqui se pelo menos houver alguem em condiçoes para consulta

    for (prioridade = 0; prioridade < tot_prioridades && flag == 0; prioridade++) {
        for (i = 0; i < totalCons && flag == 0; i++) {
            //verificar se tem prioridade
            if (pcons[i].prioridade == prioridade + 1 && pcons[i].estado == 2) {
                //  printf("O %s entrou aqui e esta a procura de medico\n", pcons[i].c->nome);
                //procurar medico
                for (j = 0; j < totalMed && flag == 0; j++)
                    if (strcmp(pcons[i].especialidade, pmed[j].especialidade) == 0 && pmed[j].estado == 0) {
                        pcons[i].m = &pmed[j];
                        pmed[j].estado = 1; //atender
                        pcons[i].estado = 3; //atender
                        printf("\t______________________________________\n\n");
                        printf("\t[MEDICALso] CONSULTA [%s] \n", pmed[j].especialidade);
                        printf("\t%s a' sala do/a especialista %s, obrigado!\n", pcons[i].c->nome, pmed[j].nome);
                        printf("\t- - - - - - -\n\n");
                        strcpy(msg.texto, "Consulta");

                        //ENVIAR PARA O MEDICO INFO
                        sprintf(fifom, FIFO_CON, pcons[i].m->pid);
                        // printf("FIFO MEDICO '%s'",fifom);
                        fd_escrita_medico = open(fifom, O_WRONLY);

                        if (fd_escrita_medico == -1) {
                            fprintf(stderr, "Erro a abrir descritor medico de escrita\n");
                            apagarFifos();
                            close(fd_escrita_medico);
                            exit(0);
                        }

                        //enviar sms ao medico com o pid do cliente vai dar consulta
                        num = write(fd_escrita_medico, &pcons[i].c->pid, sizeof (pcons[i].c->pid));
                        if (num == -1) {
                            fprintf(stderr, "Erro de escrita\n");
                            apagarFifos();
                            close(fd_escrita_medico);
                            exit(0);
                        }


                        close(fd_escrita_medico);

                        //FIM ENVIAR PARA O MEDICO INFO
                        sprintf(fifoc, FIFO_CLI, pcons[i].c->pid);
                        //printf("FIFO '%s'\n",fifoc);

                        //   printf("DEBUG APAGAR PID = %s\n",pcons[i].m->pid);
                        msg.remetente = 'b';


                        sprintf(msg.fifo_remetente, FIFO_MED, pcons[i].m->pid);


                        strcpy(msg.pid, pcons[i].m->pid);
                        strcpy(msg.assunto, "consulta");
                        strcpy(msg.texto, pcons[i].especialidade);

                        fd_escrita_cliente = open(fifoc, O_WRONLY);
                        if (fd_escrita_cliente == -1) {
                            fprintf(stderr, "Erro a abrir descritor cliente de escrita\n");
                            apagarFifos();
                            close(fd_escrita_cliente);
                            exit(0);
                        }



                        num = write(fd_escrita_cliente, &msg, sizeof (mensagem));
                        if (num == -1) {
                            fprintf(stderr, "Erro de escrita para o cliente\n");
                            apagarFifos();
                            close(fd_escrita_cliente);
                            exit(0);
                        }


                        close(fd_escrita_cliente);

                        flag = 1;
                    }
            }
        }

    }
    if (flag == 1)
        infoListaEspera();


}

void redimencionarArrayClientes(int pos) {
    int i;
    //se for para eliminar o 1 e unico, noa entra
    if (totalCons > 0) {
        for (i = pos; i < totalCons - 1; i++) {
            pcons[i].id = pcons[i + 1].id;
            pcons[i].c = pcons[i + 1].c;
            pcons[i].m = pcons[i + 1].m;
            pcons[i].estado = pcons[i + 1].estado;
            strcpy(pcons[i].especialidade, pcons[i + 1].especialidade);
            pcons[i].prioridade = pcons[i + 1].prioridade;
            // printf("DORME 5 seg [CLIENTES]\n");
            //  sleep(5);
        }
        totalCons--;
    }
}

void redimencionarArrayMedicos(int pos) {
    int i;

    //se for para eliminar o 1 e unico, noa entra
    if (totalMed > 0) {
        for (i = pos; i < totalMed - 1; i++) {
            pmed[i].id = pmed[i + 1].id;
            strcpy(pmed[i].nome, pmed[i + 1].nome);
            strcpy(pmed[i].especialidade, pmed[i + 1].especialidade);
            strcpy(pmed[i].pid, pmed[i + 1].pid);
            pmed[i].estado = pmed[i + 1].estado;
        }
        totalMed--;
    }
}

void removeClienteConsulta_delut(char * nome) {
    int i = 0, pid_expulso;
    int flag = 0;
    char fifo[40], resposta[200];
    int fd_escrita_cliente, fd_leitura_cliente, fd_leitura_medico, num;
    union sigval valor;
    valor.sival_int = 1;


    printf("\t______________________________________\n\n");
    printf("\t[MEDICALso] DELUT\n");

    if (totalCons == 0) {
        printf("\tNao há utentes para remover\n");

    } else {
        for (i = 0; i < totalCons && flag == 0; i++) {
            if (strcmp(nome, pcons[i].c->nome) == 0) {
                if (pcons[i].estado < 3) {
                    printf("\tUtente '%s' esta convidado a sair da MEDICALso e rapido!\n", pcons[i].c->nome);
                    sscanf(pcons[i].c->pid, "%d", &pid_expulso);
                    sigqueue(pid_expulso, SIGUSR1, valor);
                    flag = 1;
                    redimencionarArrayClientes(i);
                } else {
                    printf("\tUtente '%s' esta em CONSULTA com %s [%s]\n", pcons[i].c->nome, pcons[i].m->nome, pcons[i].m->especialidade);
                    flag = 1;
                }
            }

        }
        if (flag == 0)
            printf("\n\tNao existe nenhum cliente com o nome '%s'\n", nome);
    }

    printf("\t- - - - - - -\n\n");
}

void removeClienteSinal(char * pid) {

    int i;
    int flag = 0;
    for (i = 0; i < totalCons && flag == 0; i++)
        if (strcmp(pid, pcons[i].c->pid) == 0) {
            redimencionarArrayClientes(i);
        }


}

void splitString(char * frasecompleta, duaspalavras * pal, int tamanho) {
    int i, flag = 0, cont = 0;

    for (i = 0; i < strlen(frasecompleta); i++)
        if (frasecompleta[i] == ' ' && flag == 0) {
            pal[0].palavra[i] = '\0';
            flag = 1;
        } else
            if (flag == 0)
            pal[0].palavra[i] = frasecompleta[i];
        else {
            pal[1].palavra[cont] = frasecompleta[i];
            cont++;
        }
    pal[1].palavra[cont] = '\0';
}

void splitTriagem(char * resposta, int num, int idtriagem) {
    int i;
    int flag = 0;
    resposta[num] = '\0';

    for (i = 0; i < num && flag == 0; i++) {
        //enqquanto nao for espaço (enquanto escreve "geral")
        if (resposta[i] != ' ') {
            pcons[idtriagem].especialidade[i] = resposta[i];
        } else {
            //so entra aqui uma vez
            pcons[idtriagem].especialidade[i] = '\0';
            //a prioridade é um numero e por isso dá assim
            sscanf(&resposta[i + 1], "%d", &pcons[idtriagem].prioridade);
            resposta[i + 2] = '\n';
            flag = 1;
        }
    }
    pcons[idtriagem].estado = 2;

}




//pelo nome

void removeMedico_delesp(char * nome) {
    int i;
    int flag = 0;
    int pid_expulso;
    union sigval valor;
    valor.sival_int = 1;
    //se tiver em consulta não remove!!
    printf("\t______________________________________\n");
    printf("\t[MEDICALso] DELESP\n");

    if (totalMed == 0) { //nao ha medicos
        printf("Nao há especialistas para remover\n");
    } else {
        for (i = 0; i < totalMed && flag == 0; i++) {
            if (strcmp(nome, pmed[i].nome) == 0) {
                if (pmed[i].estado == 0) {
                    flag = 1;
                    printf("\tO/A especialista '%s' foi expulso do MEDICALso\n", pmed[i].nome);
                    sscanf(pmed[i].pid, "%d", &pid_expulso);
                    sigqueue(pid_expulso, SIGUSR1, valor);
                    redimencionarArrayMedicos(i);
                } else {
                    printf("\tO/A especialista '%s' que pretende remover esta em consulta\n", nome);
                    flag = 1;
                }
            }

        }
        if (flag == 0) {
            printf("Nao existe nenhum especialista com o nome '%s'\n", nome);
        }
    }

    printf("\t- - - - - - -\n\n");
}

void removeMedico_enviaSinal(char * pid) {
    int i;
    int flag = 0;
    int flagConsulta = 0;
    int pid_expulso;
    int j;

    //valor um é reconhecido no utente como expulsao
    union sigval valor;
    valor.sival_int = 1;
    //  printf("Ola\n");
    if (totalMed > 0) {
        for (i = 0; i < totalMed; i++) {
            if (strcmp(pid, pmed[i].pid) == 0) {
                sscanf(pmed[i].pid, "%d", &pid_expulso);
                sigqueue(pid_expulso, SIGUSR1, valor); //expulsa o medico

                //no caso de esse medico ter saido de forma abrupta de uma consulta
                //a intençao é remover o cliente que esta a ser atendido

                if (pmed[i].estado == 1) {
                    for (j = 0; j < totalCons && flagConsulta == 0; j++) {
                        if (strcmp(pmed[i].pid, pcons[j].m->pid) == 0 && pcons[j].estado == 3) {
                            sscanf(pcons[j].c->pid, "%d", &pid_expulso);
                            sigqueue(pid_expulso, SIGUSR1, valor);
                            printf("\t______________________________________\n\n");
                            printf("\t[MEDICALso] IMPREVISTO DO ESPECIALISTA [%s] \n", pmed[i].nome);
                            printf("\tO Especialista teve um problema pessoal.\n");
                            printf("\tTenha um bom dia '%s'\n", pcons[j].c->nome);

                            redimencionarArrayClientes(j);
                            flagConsulta = 1;
                        }
                    }
                }
                redimencionarArrayMedicos(i);
            }
        }
    }
}

void mensagemPrioridadeTriagem(int idtriagem) {
    printf("\t______________________________________\n");
    printf("\t[MEDICALso] TRIAGEM\n");
    if (pcons[idtriagem].prioridade == 1) {
        printf("\n\t[EMERGENCIA] [%d]\n", pcons[idtriagem].prioridade);
    } else if (pcons[idtriagem].prioridade == 2) {
        printf("\n\t[URGENTE] [%d]\n", pcons[idtriagem].prioridade);
    } else {
        printf("\n\t[NAO URGENTE] [%d]\n", pcons[idtriagem].prioridade);
    }
    printf("\t%s aguarde na especialidade [%s]\n", pcons[idtriagem].c->nome, pcons[idtriagem].especialidade);
    printf("\t- - - - - - -\n\n");
}

void envioValidacaoMedico(char * validade, char * fifo, char * pid) {
    int fd_escrita_medico, num;
    mensagem aux;


    //envia ao medico se foi validado ou nao. Info já consta em msg


    strcpy(aux.assunto, "inscricao medico");
    strcpy(aux.texto, validade);
    aux.remetente = 'b';
    sprintf(fifo, FIFO_MED, pid);
    sprintf(aux.pid, "%d", getpid());

    fd_escrita_medico = open(fifo, O_WRONLY);
    if (fd_escrita_medico == -1) {
        fprintf(stderr, "Erro a abrir o pipe escrita do medico\n");
        close(fd_escrita_medico);
        exit(0);
    }

    num = write(fd_escrita_medico, &aux, sizeof (mensagem));
    if (num == -1) {
        fprintf(stderr, "Erro a enviar mensagem\n");
        apagarFifos();
        exit(0);
    }

    close(fd_escrita_medico);
}

void envioValidacaoCliente(char * validade, char * fifo, char * pid) {
    int fd_escrita_cliente, num;
    mensagem aux;

    //envia ao cliente se foi validado ou nao. Info já consta em msg

    sprintf(fifo, FIFO_CLI, pid);
    /*
        printf("O nome do fifo = %s\n", fifo);
     */



    sprintf(pid, "%d", getpid());

    aux.remetente = 'b';
    strcpy(aux.assunto, "inscricao cliente");
    strcpy(aux.texto, validade);
    sprintf(aux.pid, "%d", getpid());


    fd_escrita_cliente = open(fifo, O_WRONLY);
    if (fd_escrita_cliente == -1) {
        fprintf(stderr, "Erro a abrir o pipe escrita do cliente\n");
        close(fd_escrita_cliente);
        exit(0);
    }
    num = write(fd_escrita_cliente, &aux, sizeof (mensagem));
    if (num == -1) {
        fprintf(stderr, "Erro a escrever para cliente\n");
        apagarFifos();
        exit(0);
    }
    close(fd_escrita_cliente);

}

void mensagemPresenca(int pos, int s) {
    printf("\t______________________________________\n");
    printf("\t[MEDICALso] PRESENCA\n");
    printf("\t(SINAL '%d') Especialista %s '%s' assinalou a sua presenca [%s].\n", s, pmed[pos].nome, pmed[pos].especialidade, pmed[pos].pid);
    printf("\t- - - - - - -\n\n");
}

void mensagemIntruso(int pid, int s) {
    printf("\t______________________________________\n");
    printf("\t(CUIDADO '%d') Um intruso de pid %d esta a tentar sabotar o sistema!\n", s, pid);
    printf("\t- - - - - - -\n\n");

}

void mensagemSaidaUtente(int pos, int s) {
    printf("\t______________________________________\n");
    printf("\t[MEDICALso] SAIDA UTENTE\n");
    printf("\tTotal: [%d]\n", totalCons - 1);
    printf("\t(SINAL'%d') Utente %s desistiu da consulta.\n", s, pcons[pos].c->nome);
    printf("\t- - - - - - -\n\n");

}

void mensagemSaidaEspecialista(int pos, int s) {
    printf("\t______________________________________\n");

    printf("\t[MEDICALso] SAIDA ESPECIALISTA\n");
    printf("\tTotal: [%d]\n", totalMed - 1);
    printf("\t(SINAL'%d') Medico/a %s [%s] abandonou o sistema.\n", s, pmed[pos].nome, pmed[pos].especialidade);
    printf("\t- - - - - - -\n\n");
}

void trataSinal(int s, siginfo_t *info, void *contexto) {
    int i, flag = 0;
    char pid[10];
    sprintf(pid, "%d", info->si_pid);

    if (s == SIGUSR2) { // presencaMedicos SIGUSR2
        for (i = 0; i < totalMed && flag == 0; i++)
            if (strcmp(pid, pmed[i].pid) == 0) {
                mensagemPresenca(i, s);
                pidMedicos[i] = 0;
                flag = 1;
            }
        if (flag == 0) {
            mensagemIntruso(info->si_pid, s);
        }
    } else if (s == SIGUSR1) { //apontarSaidas SIGUSR1
        if (info->si_value.sival_int == 0) {
            for (i = 0; i < totalCons && flag == 0; i++) {
                if (strcmp(pid, pcons[i].c->pid) == 0) {
                    pthread_mutex_lock(&trinco);
                    mensagemSaidaUtente(i, s);
                    redimencionarArrayClientes(i);
                    pthread_mutex_unlock(&trinco);
                    flag = 1;
                }
            }
        } else if (info->si_value.sival_int == 1) {
            for (i = 0; i < totalMed && flag == 0; i++) {
                if (strcmp(pid, pmed[i].pid) == 0) {
                    pthread_mutex_lock(&trinco);
                    mensagemSaidaEspecialista(i, s);
                    redimencionarArrayMedicos(i);
                    pthread_mutex_unlock(&trinco);
                    flag = 1;
                }
            }
        }

        if (flag == 0) {
            mensagemIntruso(info->si_pid, s);
        }
    } else if (s == SIGINT) { //sinalDois SIGINT
        vouEmbora();
        apagarFifos();
        exit(0);

    }
}



//GJCS

void mandarFilas() {
    nomesEspecialidades nEsp[TAM_ESP] = {"oftalmologia", "neurologia", "estomatologia", "ortopedia", "geral"};
    int i, j, k, conta = 0, totalPrioridade = 3, flagVazia = 1;
    int flagLimite = 0;

    printf("\t______________________________________\n");
    printf("\t[MEDICALso] FILA\n");



    for (i = 0; i < TAM_ESP; i++) {
        conta = 1;

        if (contarEsperaConsEspecialidade(nEsp[i].nome) > 0) { //se tiver alguem dessa especialidade
            flagLimite = 0;
            printf("\n\t[%s]\n", nEsp[i].nome);
            for (k = 0; k < totalPrioridade && flagLimite == 0; k++) {
                for (j = 0; j < totalCons && flagLimite == 0; j++) {
                    if (strcmp(nEsp[i].nome, pcons[j].especialidade) == 0 && pcons[j].prioridade == k + 1) {
                        if (pcons[j].estado == 2) {
                            if (conta <= 5) {
                                printf("\t<->[%dº] %s prioridade [%d]\n", conta, pcons[j].c->nome, pcons[j].prioridade);
                                conta++;
                                flagVazia = 0;
                            } else
                                flagLimite = 1;
                        }
                    }

                }

            }
        }
    }
    if (flagVazia == 1)
        printf("\tNao ha fila neste momento.\n");


    printf("\t- - - - - - -\n\n");

    mostrarOpcoes();
}

int quemMandouSintomas(char * pid) {
    int i;
    for (i = 0; i < totalCons; i++) {
        if (strcmp(pid, pcons[i].c->pid) == 0)
            return i;
    }
}

void vouEmbora() {
    int i, j, pid;
    //printf("Funcao encerramento do balcao\n");
    //sinceramente isto só serve para nao dar erro
    union sigval valor;
    valor.sival_int = 0;

    for (i = 0; i < totalCons; i++) {
        pid = atoi(pcons[i].c->pid);
        sigqueue(pid, SIGUSR1, valor);
    }

    for (j = 0; j < totalMed; j++) {
        pid = atoi(pmed[j].pid);
        sigqueue(pid, SIGUSR1, valor);
    }

}

void fimConsulta(char * pid) {
    int flag = 0;
    int i;


    for (i = 0; i < totalCons && flag == 0; i++) {
        //compara o medico que tem o pid tal e convem que tenha o estado a 3 para ficar a 4. No caso de ter dado uma consulta que ja acabou, apanhava aqui e dava erro
        /*
                printf("pcons[%d].m->pid = %s\n",i,pcons[i].m->pid);
                printf("pcons[%d].m->estado = %d\n",i,pcons[i].estado);
         */
        if (pcons[i].estado == 3) {
            if (strcmp(pid, pcons[i].m->pid) == 0) {
                printf("\n\t______________________________________\n");
                printf("\t[MEDICALso] FIM CONSULTA [%s]\n", pcons[i].m->especialidade);
                printf("\tTerminou a consulta do/a especialista %s com utente %s.\n", pcons[i].m->nome, pcons[i].c->nome);
                printf("\t- - - - - - -\n\n");

                pcons[i].estado = 4; //tornou-se inutil mas ainda assim escolho manter. O estado 4 era o fim de consulta
                redimencionarArrayClientes(i); //é a funcao que ajusta array clientes!
                pcons[i].m->estado = 0;
                flag = 1;
            }
        }


    }

}

void medicoAbandonouConsulta(char * pid) {
    int flag = 0;
    int i;


    for (i = 0; i < totalCons && flag == 0; i++) {
        if (pcons[i].estado == 3) {
            if (strcmp(pid, pcons[i].m->pid) == 0) {
                printf("\n\t______________________________________\n");
                printf("\t[MEDICALso] ESPECIALISTA [%s] ABANDONOU CONSULTA\n", pcons[i].especialidade);
                printf("\tO utente '%s' ficou sem especialista a meio da consulta.\n", pcons[i].c->nome);
                printf("\tPedimos desculpa, volte outro dia.\n");
                printf("\t- - - - - - -\n\n");

                pcons[i].estado = 4; //tornou-se inutil mas ainda assim escolho manter. O estado 4 era o fim de consulta
                redimencionarArrayClientes(i); //é a funcao que ajusta array clientes!
                flag = 1;
            }
        }


    }

}



//entra aqui se o anterior não for chamado para consulta

void infoListaEspera() {
    int i, j, conta = 0, fd_escrita_cliente, num;
    mensagem msg;
    // printf("OLAAA MALTA!\n");
    char aux[3];
    char fifocliente[40];
    for (i = 0; i < totalCons; i++) {

        if (pcons[i].estado == 2) {
            // printf("DEBUG analisado lista espera = '%s'\n", pcons[i].c->nome);
            // printf(">>Sms ao %s a informar de quantas pessoas tem a sua frente(total MEDIC %d)\n", pcons[i].c->nome,totalCons);
            conta = 0;
            for (j = 0; j < totalCons; j++) {
                if (pcons[j].estado == 2) {
                    if (i != j && strcmp(pcons[i].especialidade, pcons[j].especialidade) == 0) {
                        if (pcons[i].prioridade > pcons[j].prioridade)
                            conta++;

                        if (j < i && pcons[i].prioridade == pcons[j].prioridade)
                            conta++;


                    }
                }
            }
            //  strcpy(msg.assunto,pcons[i].especialidade);
            strcpy(msg.assunto, "fila");
            sprintf(fifocliente, FIFO_CLI, pcons[i].c->pid);
            // printf("TOTAL NUM %d\n", conta);

            //fazer o formato manhoso de [prioridade],[conta],[especialista]
            sprintf(msg.texto, "%d", pcons[i].prioridade);
            sprintf(aux, "%d", conta);
            // printf("DEBUG tamanho aux = %lu\n",strlen(aux));
            strcat(msg.texto, aux);
            strcat(msg.texto, pcons[i].especialidade);


            sprintf(msg.pid, "%d", getpid());
            msg.remetente = 'b';


            //printf("fd_escrita_cliente = %d\n",fd_escrita_cliente);
            fd_escrita_cliente = open(fifocliente, O_WRONLY);
            if (fd_escrita_cliente == -1) {
                fprintf(stderr, "8Erro a abrir o pipe escrita do cliente\n");
                close(fd_escrita_cliente);
                exit(0);
            }
            num = write(fd_escrita_cliente, &msg, sizeof (mensagem));
            if (num == -1) {
                fprintf(stderr, "Erro a enviar mensagem\n");
                apagarFifos();
                exit(0);
            }
            close(fd_escrita_cliente);

            conta++;

        }
    }
}

int funcaofreqX(char * numero) {
    int v;
    int i, flag = 1;

    /*
        printf("Debug numero str = %s\n", numero);
        printf("strlen(numero) = %ld\n", strlen(numero));
     */

    if (strlen(numero) == 1 && numero[0] == '-') {
        flag = 0;

    } else {
        for (i = 0; i < strlen(numero) && flag == 1; i++) {
            if (i == 0 && numero[i] == '-') {
                flag = 1;
            } else if (isdigit(numero[i])) {
                flag = 1;
            } else {
                flag = 0;
            }
        }
    }

    if (flag == 1) {
        v = atoi(numero);

        if (v >= 5) {
            VALORTEMPO = v;
            printf("\tFrequencia da mostragem do tempo alterada para %d.\n", VALORTEMPO);
            return 1;
        } else
            printf("O valor %d invalido. Digite numeros superiores a 4 [segundos].\n", v);
    } else {
        printf("Introduza valores numericos a seguir ao 'freq'.\n");
    }
    return 0;
}

void *funcao_threads(void *dados) {
    int i;
    TDATA * ptdados;
    int *pnum;
    mensagem msg;
    int num;
    cliente auxC;
    medico auxM;

    char fifo[40];
    int idtriagem = -1;
    int fd_leitura_cliente, fd_leitura_medico;


    ptdados = (TDATA *) dados;

    setbuf(stdout, NULL);

    do {
        //printf("O id n %d do CONTINUA ESTA A %d \n", ptdados->id,ptdados->continua);
        if (ptdados->id == 0 && ptdados->continua == 1) {
            num = read(ptdados->fd, &auxC, sizeof (cliente));
            if (num == -1) {
                fprintf(stderr, "Erro a ler cliente\n");
                apagarFifos();
                close(ptdados->fd);
                exit(0);
            }

            // msg.remetente = 'b';
            if (num == sizeof (cliente)) {

                if (strcmp("sair", auxC.pid) == 0) {
                    // printf("...(Desbloqueado read 'CLIENTE' da thread)\n");
                    close(ptdados->fd);
                } else {

                    //msg.remetente = 'b';
                    printf("\n\t______________________________________\n");
                    if (insAcumuladaClientes == MAXCLIENTES) {
                        printf("\t[MEDICALso] CLIENTES LIMITE\n");
                        printf("\t[%s] O MEDICALso atingiu o numero maximo de clientes. Lamentamos %s.\n", auxC.pid, auxC.nome);

                        strcpy(msg.texto, "negada");
                    } else {
                        pthread_mutex_lock(ptdados->ptrinco);
                        clientesEntradas(auxC); //incrementa clientes
                        addClientes_Medicalso();
                        pthread_mutex_unlock(ptdados->ptrinco);
                        strcpy(msg.texto, "validada");
                    }
                    printf("\t- - - - - - -\n\n");
                    envioValidacaoCliente(msg.texto, fifo, auxC.pid);
                }
            }
            //FIM CLIENTES######################################################
        } else if (ptdados->id == 1 && ptdados->continua == 1) {

            num = read(ptdados->fd, &auxM, sizeof (medico));
            if (num == -1) {
                fprintf(stderr, "Erro a receber medico\n");
                apagarFifos();
                exit(0);
            }
            fflush(stdout);
            //     pthread_mutex_lock(ptdados->ptrinco);
            if (num == sizeof (medico)) {
                if (strcmp("sair", auxM.pid) == 0) {
                    //  printf("...(Desbloqueado read 'MEDICO' da thread)\n");
                    close(ptdados->fd);
                } else {
                    printf("\n\t______________________________________\n");
                    if (insAcumuladaMedicos == MAXMEDICOS) {

                        printf("\t[MEDICALso] MEDICOS LIMITE\n");
                        printf("\t[%s] O MEDICALso atingiu o numero maximo de medicos. Lamentamos %s [%s].\n", auxM.pid, auxM.nome, auxM.especialidade);
                        printf("\t- - - - - - -\n\n");
                        //vai comunicar com o medico o seu estado (de invalidado pelo sistema)
                        strcpy(msg.texto, "negada");
                    } else {
                        pthread_mutex_lock(ptdados->ptrinco);
                        addMedico(auxM); //aciciona no sistema
                        pthread_mutex_unlock(ptdados->ptrinco);
                        //vai comunicar com o medico o seu estado (de validado pelo sistema)
                        strcpy(msg.texto, "validada");

                    }

                    envioValidacaoMedico(msg.texto, fifo, auxM.pid);

                }
            }

        } else if (ptdados->id == 2 && ptdados->continua == 1) {
            num = read(ptdados->fd, &msg, sizeof (msg));
            if (num == -1) {
                fprintf(stderr, "Erro de leitura de mensagem\n");
                apagarFifos();
                close(ptdados->fd);
                exit(0);
            }
            if (num == sizeof (msg)) {
                //desbloquear thread para ir embora
                if (strcmp(msg.assunto, "irembora") != 0) {
                    //   printf("...(Desbloqueado read 'MENSAGEM' da thread)\n"); 
                    if (strcmp(msg.assunto, "sintomas") == 0 && msg.remetente == 'c') {
                        //COMUNICAR COM CLASSIFICADOR
                        write(balcao_class[1], strcat(msg.texto, "\n"), strlen(msg.texto) + 1);
                        if (num == -1) {
                            fprintf(stderr, "Erro de escrita do pipe anonimo\n");
                            apagarFifos();
                            close(fd_leitura_cliente);
                            close(fd_leitura_medico);
                            close(balcao_class[1]);
                            exit(0);
                        }
                        num = read(class_balcao[0], msg.texto, sizeof (msg.texto) - 1);
                        if (num == -1) {
                            fprintf(stderr, "Erro de leitura do pipe anonimo\n");
                            apagarFifos();
                            close(fd_leitura_cliente);
                            close(fd_leitura_medico);
                            close(class_balcao[0]);
                            exit(0);
                        }
                        //FIM COMUNICAÇÃO COM CLASSIFICADOR
                        pthread_mutex_lock(ptdados->ptrinco);
                        idtriagem = quemMandouSintomas(msg.pid);


                        //funcao para tratar resposta do classificador
                        splitTriagem(msg.texto, num, idtriagem);
                        //ENVIAR O AGUARDA NA SALA DE TRIAGEM PELO ESPECIALISTA X
                        mensagemPrioridadeTriagem(idtriagem);

                        //enviar também quem está à sua frente
                        infoListaEspera(pcons, totalCons);
                        pthread_mutex_unlock(ptdados->ptrinco);
                    } else if (strcmp(msg.assunto, "fimconsulta") == 0 && msg.remetente == 'm') {
                        if (strcmp(msg.texto, "abandono") == 0) { //(msg.texto, "abandono");
                            pthread_mutex_lock(ptdados->ptrinco);
                            medicoAbandonouConsulta(msg.pid);
                            pthread_mutex_unlock(ptdados->ptrinco);
                        } else {
                            //fim consulta recebe o pid do medico que acabou a consulta e assim vai "arranjar"
                            pthread_mutex_lock(ptdados->ptrinco);
                            fimConsulta(msg.pid);
                            pthread_mutex_unlock(ptdados->ptrinco);
                        }
                    }
                } else {
                    close(ptdados->fd);
                }
            }
        }
        //FIM MENSAGENS########################################
        // printf("...(MEXER CONSULTAS a thread '%s')\n", ptdados->nome);

        //atendimentoConsulta basicamente ve se tem alguém com a triagem já feita pronto para consulta     
        pthread_mutex_lock(ptdados->ptrinco);
        if (atendimentoConsulta() != -1) {
            atribuirMedico();
        }
        pthread_mutex_unlock(ptdados->ptrinco);
        if (ptdados->continua)
            mostrarOpcoes();
    } while (ptdados->continua);
    printf("...(A terminar a thread '%s')\n", ptdados->nome);
    pthread_exit(NULL);
}

void *funcao_freq(void *dados) {

    T_DATA_FREQ * ptdados;
    ptdados = (T_DATA_FREQ *) dados;

    do {

        // pthread_mutex_lock(ptdados->ptrinco);
        if (ptdados->continua == 1)
            sleep(VALORTEMPO);

        // pthread_mutex_unlock(ptdados->ptrinco);
        if (ptdados->continua == 1) {
            pthread_mutex_lock(ptdados->ptrinco);
            mandarFilas();
            pthread_mutex_unlock(ptdados->ptrinco);
        }
    } while (ptdados->continua == 1);
    printf("...(A terminar a thread 'freq')\n");
    pthread_exit(NULL);
}

void *funcao_controloPids(void *dados) {

    T_DATA_FREQ * ptdados;
    ptdados = (T_DATA_FREQ *) dados;
    char auxPID [10];
    int i;
    int tempo = 25;
    int flagEntrou = 0;
    int flagExpulsos;

    do {
        flagEntrou = 0;
        flagExpulsos = 0;
        pthread_mutex_lock(ptdados->ptrinco);
        if (totalMed > 0 && ptdados->continua == 1) {
            flagEntrou = 1;
            printf("\n\t______________________________________\n");
            printf("\t[MEDICALso] CONTROLO DE ESPECIALISTAS\n");
            printf("\tOs especialistas tem [%d] segundos para assinalar a sua presenca\n", tempo);
            for (i = 0; i < totalMed; i++) {
                sscanf(pmed[i].pid, "%d", &pidMedicos[i]);
            }
            mostraPIDmedicos();
            printf("\t- - - - - - -\n\n");
            mostrarOpcoes();
        }

        pthread_mutex_unlock(ptdados->ptrinco);
        //se receber sinal 

        // lolito
        //é propositado que o alarme esteja de x em x tempo mesmo que não faça nada. 
        //sem evidencias, penso que ter um while em ciclo constantemente possa
        // forçar o processador. Por isso, deixo assim
        if (ptdados->continua == 1)
            sleep(tempo);

        if (flagEntrou == 1 && ptdados->continua == 1) {
            if (totalMed > 0) {
                pthread_mutex_lock(ptdados->ptrinco);
                printf("\t______________________________________\n");
                printf("\t[MEDICALso] CONTROLO ELIMINAR\n");
                printf("\tO Balcao ira eliminar quem nao enviou sinal...\n");


                for (i = 0; i < totalMed; i++) {
                    strcpy(auxPID, "");
                    if (pidMedicos[i] != 0) {
                        printf("\t>[%s] especialista '%s' nao enviou sinal.\n\tA remover do sistema.\n", pmed[i].pid, pmed[i].nome);
                        sprintf(auxPID, "%d", pidMedicos[i]);
                        // printf("PID encaminhado para o removeMedicosSinal = '%s'\n",auxPID);
                        removeMedico_enviaSinal(auxPID);
                        flagExpulsos = 1;
                    }
                }

                if (flagExpulsos == 0)
                    printf("\t(Todos enviaram o sinal)\n");
                printf("\t- - - - - - -\n\n");
                pthread_mutex_unlock(ptdados->ptrinco);
            }
        }

    } while (ptdados->continua == 1);
    printf("...(A terminar a thread 'controloPID')\n");
    pthread_exit(NULL);
}

/*
MAIN MAIN MAIN MAIN MAIN MAIN MAIN MAIN MAIN MAIN MAIN MAIN MAIN MAIN MAIN MAIN MAIN MAIN MAIN MAIN MAIN 
MAIN MAIN MAIN MAIN MAIN MAIN MAIN MAIN MAIN MAIN MAIN MAIN MAIN MAIN MAIN MAIN MAIN MAIN MAIN MAIN MAIN 
MAIN MAIN MAIN MAIN MAIN MAIN MAIN MAIN MAIN MAIN MAIN MAIN MAIN MAIN MAIN MAIN MAIN MAIN MAIN MAIN MAIN 
 */

int main(int argc, char** argv) {


    char comando[200];
    int res, estado, num;
    //DESCRITORES
    int fd_escrita_medico, fd_leitura_medico;
    int fd_escrita_cliente, fd_leitura_cliente;
    int fd_leitura_mensagens, fd_escrita_mensagens;

    //FIM DESCRITORES
    duaspalavras duas_pal[2] = {"", ""};
    nomesEspecialidades nEsp[TAM_ESP] = {"oftalmologia", "neurologia", "estomatologia", "ortopedia", "geral"};
    int inscricoes_medicos_dia = 0;
    cliente auxC;
    medico auxM;
    mensagem msg;
    struct timeval tempo;

    struct sigaction act;


    int i;
    //estruturas
    TDATA tinfo[NTHREADS];
    T_DATA_FREQ tinfo_freq;
    T_DATA_FREQ tinfo_pid;


    pthread_t tarefa [NTHREADS];
    pthread_t thread_freq;
    pthread_t thread_pids;

    //  pthread_mutex_t trinco; //criar mutex 
    pthread_mutex_init(&trinco, NULL); //Inicializar


    act.sa_sigaction = trataSinal;
    act.sa_flags = SA_SIGINFO;
    sigaction(SIGUSR2, &act, NULL);
    sigaction(SIGUSR1, &act, NULL);
    sigaction(SIGINT, &act, NULL);
    sigaction(SIGALRM, &act, NULL);

    setbuf(stdout, NULL);
    valorVA();

    printf("MAXCLIENTES[%d] MAXMEDICOS[%d]\n", MAXCLIENTES, MAXMEDICOS);
    //alocar espaço para ambos
    alocMaxMedicos();
    pidMedicos = alocMaxPidMedicos();

    alocMaxClientes();
    alocMaxConsultas();
    tratarFifo();


    //PIPE CLIENTE
    fd_leitura_cliente = open(FIFO_SRV_CLI, O_RDWR); //nao bloqueante, simula o balcao como seu cliente proprio
    if (fd_leitura_cliente == -1) {
        fprintf(stderr, "Erro a abrir o pipe do balcao para recebimento de clientes\n");
        exit(0);
    }

    //PIPE Medico
    fd_leitura_medico = open(FIFO_SRV_MED, O_RDWR);
    if (fd_leitura_medico == -1) {
        fprintf(stderr, "Erro a abrir o pipe do balcao para recebimento de medicos\n");
        exit(0);
    }

    //PIPE mensagens
    fd_leitura_mensagens = open(FIFO_SRV_SMS, O_RDWR);
    if (fd_leitura_mensagens == -1) {
        fprintf(stderr, "Erro a abrir o pipe do balcao para recebimento das mensagens\n");
        exit(0);
    }

    //anonimos
    pipe(balcao_class);
    pipe(class_balcao);

    strcpy(tinfo[0].nome, "clientes");
    strcpy(tinfo[1].nome, "medicos");
    strcpy(tinfo[2].nome, "mensagens");
    tinfo[0].fd = fd_leitura_cliente;
    tinfo[1].fd = fd_leitura_medico;
    tinfo[2].fd = fd_leitura_mensagens;
    // printf("(0)-%d (1)-%d (2)-%d \n", fd_leitura_cliente, fd_leitura_medico, fd_leitura_mensagens);


    //criar 3 threads
    for (i = 0; i < NTHREADS; i++) {
        tinfo[i].id = i;
        tinfo[i].continua = 1;
        tinfo[i].ptrinco = &trinco;
        pthread_create(&tarefa[i], NULL, funcao_threads, (void *) &tinfo[i]);
    }



    //thread que controloMedicos
    tinfo_pid.continua = 1;
    tinfo_pid.ptrinco = &trinco;
    pthread_create(&thread_pids, NULL, funcao_controloPids, (void *) &tinfo_pid);



    //thread que mostra filas
    tinfo_freq.continua = 1;
    tinfo_freq.ptrinco = &trinco;
    pthread_create(&thread_freq, NULL, funcao_freq, (void *) &tinfo_freq);

    res = fork();
    if (res == 0) {
        //scanf le do pip
        close(balcao_class[1]);
        close(STDIN_FILENO);
        dup(balcao_class[0]);
        close(balcao_class[0]);
        // printf escreve no PIPE balcao_class
        close(class_balcao[0]);
        close(STDOUT_FILENO);
        dup(class_balcao[1]);
        close(class_balcao[1]);
        execl("classificador", "classificador", NULL);
        fprintf(stderr, "Erro de permissoes no classificador\nDigite na linha de comandos 'chmod 777 classificador'\n");
        exit(33);
    } else {

        close(balcao_class[0]);
        close(class_balcao[1]);

        do {
            //  a thread tempo apareceu durante o mostrar 
            //opçoes. foi por isto que meti o lock aqui
            pthread_mutex_lock(&trinco);
            mostrarOpcoes();
            strcpy(comando, "");
            pthread_mutex_unlock(&trinco);
            fflush(stdout);
            scanf(" %[^\n]", comando);

            if (strcmp(comando, "utentes") == 0) {
                pthread_mutex_lock(&trinco);
                mostraUtentes(nEsp, TAM_ESP);
                pthread_mutex_unlock(&trinco);
            } else if (strcmp(comando, "especialistas") == 0) {
                pthread_mutex_lock(&trinco);
                mostraEspecialistas(pmed, totalMed, pcons, totalCons);
                pthread_mutex_unlock(&trinco);

            } else if (strcmp(comando, "encerra") != 0) {
                //parte o comando em duas palavras
                strcpy(duas_pal[0].palavra, "");
                strcpy(duas_pal[1].palavra, "");
                splitString(comando, duas_pal, TAM_PAL);


                if (strcmp(duas_pal[0].palavra, "delut") == 0 && strcmp(comando, "delut") != 0) {
                    pthread_mutex_lock(&trinco);
                    removeClienteConsulta_delut(duas_pal[1].palavra);
                    pthread_mutex_unlock(&trinco);
                } else if (strcmp(duas_pal[0].palavra, "delesp") == 0 && strcmp(comando, "delesp") != 0) {
                    pthread_mutex_lock(&trinco);
                    removeMedico_delesp(duas_pal[1].palavra);
                    pthread_mutex_unlock(&trinco);
                } else if (strcmp(duas_pal[0].palavra, "freq") == 0 && strcmp(comando, "freq") != 0) {
                    if (funcaofreqX(duas_pal[1].palavra) == 1)
                        pthread_kill(thread_freq, SIGALRM);

                }
                /*
                                else if(strcmp("default", comando) != 0);
                                    printf("'%s' -> Comando inexistente!\n",comando);
                 */

            }

        } while (strcmp("encerra", comando) != 0);

        strcpy(comando, "#fim");
        strcat(comando, "\n");
        write(balcao_class[1], comando, strlen(comando));

        wait(&estado);
        if (WIFEXITED(estado)) {
            printf("...A MEDICALso ira' abrir amanha. (classificador fechou [%d]) \n", WEXITSTATUS(estado));
        }
    }



    //fechar o que nao será preciso
    //o classificador ainda tem de ler o #fim por isso so será enviado aqui

    close(balcao_class[1]);
    close(class_balcao[0]);

    for (i = 0; i < NTHREADS; i++) {
        tinfo[i].continua = 0;
        if (strcmp("clientes", tinfo[i].nome) == 0) {
            strcpy(auxC.pid, "sair");

            fd_escrita_cliente = open(FIFO_SRV_CLI, O_WRONLY);
            if (fd_escrita_cliente == -1) {
                fprintf(stderr, "Erro a abrir o FIFO do servidor\n");
                close(fd_escrita_cliente);
                exit(0);
            }
            num = write(fd_escrita_cliente, &auxC, sizeof (cliente));
            if (num == -1) {
                fprintf(stderr, "Erro a escrever no FIFO do servidor\n");
                close(fd_escrita_cliente);
                exit(0);
            }
            close(fd_escrita_cliente);
        } else if (strcmp("medicos", tinfo[i].nome) == 0) {
            strcpy(auxM.pid, "sair");

            fd_escrita_medico = open(FIFO_SRV_MED, O_WRONLY);
            if (fd_escrita_medico == -1) {
                fprintf(stderr, "Erro a abrir o FIFO do servidor\n");
                close(fd_escrita_medico);
                exit(0);
            }
            num = write(fd_escrita_medico, &auxM, sizeof (medico));
            if (num == -1) {
                fprintf(stderr, "Erro a escrever no FIFO do servidor\n");
                close(fd_escrita_medico);
                exit(0);
            }
            close(fd_escrita_medico);
        } else {
            strcpy(msg.assunto, "irembora");

            fd_escrita_mensagens = open(FIFO_SRV_SMS, O_WRONLY);
            if (fd_escrita_mensagens == -1) {
                fprintf(stderr, "Erro a abrir o FIFO do servidor\n");
                close(fd_escrita_mensagens);
                exit(0);
            }
            num = write(fd_escrita_mensagens, &msg, sizeof (mensagem));
            if (num == -1) {
                fprintf(stderr, "Erro a escrever no FIFO do servidor\n");
                close(fd_escrita_mensagens);
                exit(0);
            }
            close(fd_escrita_mensagens);

        }

        pthread_join(tarefa[i], NULL);
        // printf("fim da %d\n",i);
    }

    //vou embora
    vouEmbora(pcons, totalCons, pmed, totalMed);



    tinfo_freq.continua = 0;
    pthread_kill(thread_freq, SIGALRM);
    pthread_join(thread_freq, NULL);

    tinfo_pid.continua = 0;
    pthread_kill(thread_pids, SIGALRM);
    pthread_join(thread_pids, NULL);
    apagarFifos();

    pthread_mutex_destroy(&trinco);

    exit(0);
    return 0;
}





