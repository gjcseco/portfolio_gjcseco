
#ifndef BALCAO_H
#define BALCAO_H

void apagarFifos();
void alocMaxMedicos();
int * alocMaxPidMedicos();
void mostraPIDmedicos();
void alocMaxClientes();
void addMedico(medico aux);
void alocMaxConsultas();
void mostrarOpcoes();
void mostraEspecialistas();
void valorVA();
void tratarFifo();
void clientesEntradas(cliente cli);
void addClientes_Medicalso();
int contarEsperaConsEspecialidade(char * nomeEsp);
void mostraUtentes(pnomesEspecialidades nEsp, int tam);
int atendimentoConsulta();
void atribuirMedico();
void redimencionarArrayClientes(int pos);
void removeClienteConsulta_delut(char * nome);
void removeClienteSinal(char * pid);
void splitString(char * frasecompleta, duaspalavras * pal, int tamanho);
void splitTriagem(char * resposta, int num, int idtriagem);
void removeMedico_delesp(char * nome);
void removeMedicoSinal(char * pid);
void mensagemPrioridadeTriagem(int idtriagem);
void envioValidacaoMedico(char * validade, char * fifo, char * pid);
void envioValidacaoCliente(char * validade, char * fifo, char * pid);














void mandarFilas();

int quemMandouSintomas(char * pid);

void vouEmbora();

void fimConsulta(char * pid);

//entra aqui se o anterior não for chamado para consulta

void infoListaEspera();

int funcaofreqX(char * numero);

void *funcao_threads(void *dados);

void *funcao_freq(void *dados);

void *funcao_controloPids(void *dados);



#endif /* BALCAO_H */

