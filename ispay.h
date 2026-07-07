#ifndef ISPAY_H
#define ISPAY_H

// Michele Menga 20240046
// Derick Luvumbo 20240538
// Frederico Bernardo 20240688

typedef struct usuario
{
    int id;
    char numero_adesao[9]; 
    char nome[100];
    char senha[20];
    char iban[22];
    int nivel;             
    char estado_conta[20]; // 
    char tel[20];
    float saldo;
} User;

typedef struct No
{
    User usuario;
    struct No *prox;
} Lista_Cliente;

// mil usuarios
#define TAM 1000

typedef struct
{
    Lista_Cliente *tabela[TAM];
} HashTable;



#define MAX_VERTICES 1000
#define MAX_ATMS 10
#define MAX_LOCAIS 7

typedef struct {
    char local[30];
    float montante;
    int ativo;
} ATM;


extern int grafo_local[MAX_LOCAIS][MAX_LOCAIS];
extern char *nomes_locais[MAX_LOCAIS];

typedef struct Aresta
{
    int destino;      
    float peso_total; // soma de todos os valores ja transferidos nesta rota
    int quantidade;   // quantas transferencias ja aconteceram nesta rota
    struct Aresta *prox;
} Aresta;

// Um vertice = um cliente, com a lista das suas arestas de saida
typedef struct
{
    int existe;      // recebe 1 se este cliente ja participou nalguma transferencia
    Aresta *arestas; // lista ligada das rotas de saida deste cliente
} Vertice;

typedef struct
{
    Vertice vertices[MAX_VERTICES];
} Grafo;

// Estrutura auxiliar para o ranking de volume 
typedef struct
{
    int id;
    float volume_total; // soma de tudo o que o cliente enviou
} EntradaRanking;

void inserirUsuario(HashTable *ht, User usuario);
void inicializarHashTable(HashTable *ht);
int idExiste(HashTable *ht, int id);
int gerarIdUnico(HashTable *ht);
int Nconta_Existe(HashTable *ht, char iban[]);
void gerarIbanUnico(HashTable *ht, char iban[]);
int login(HashTable *ht, int *idLogado);

//Aqui temos um conjunto de codigos de estados
#define LOGIN_INVALIDO 0
#define LOGIN_ADMIN 1
#define LOGIN_CLIENTE 2
#define LOGIN_BLOQUEADO -1
#define LOGIN_ENCERRADO -2
int procurar_user(HashTable *ht, char nome[]);
int encerrar_conta(HashTable *ht, int id);
int desativar_conta(HashTable *ht, int id);
int desbloquear_conta(HashTable *ht, int id);
void load_db(HashTable *ht);
void save_db(HashTable *ht);
void tolowercase(char *nome);
Lista_Cliente* consultar(HashTable *ht, int id);
void limpar_buffer();
void atms_salvar(ATM atms[], int qtd_atms);
void atms_carregar(ATM atms[], int *qtd_atms);

void listaUsuarios(HashTable *ht);
Lista_Cliente* depositarMoney(HashTable *ht, int id, float montante);
Lista_Cliente* levantarMoney(HashTable *ht, int id, float montante);



void grafo_inicializar(Grafo *g);
void grafo_adicionar_transferencia(Grafo *g, int origem, int destino, float valor);
int grafo_existe_caminho(Grafo *g, int origem, int destino); // BFS
int grafo_tem_ciclo_a_partir(Grafo *g, int origem);          // DFS (anti-lavagem de dinheiro)
void grafo_imprimir_rede(Grafo *g);
void grafo_ranking_volume(Grafo *g, int top_n);
void grafo_historico_cliente(Grafo *g, int idCliente);
void grafo_destruir(Grafo *g);
void grafo_salvar(Grafo *g);
void grafo_carregar(Grafo *g);
Lista_Cliente *buscar_usuario_por_id(HashTable *ht, int id);
Lista_Cliente *buscar_usuario_por_iban(HashTable *ht, char iban[]);
// Aqui estou escrever códigos de retorno para o menu dar mensagens específicas e tornar a compreensão do código fácil
#define TRANSF_OK 1
#define TRANSF_ORIGEM_INEXISTENTE -1
#define TRANSF_DESTINO_INEXISTENTE -2
#define TRANSF_ORIGEM_INATIVA -3
#define TRANSF_DESTINO_INATIVA -4
#define TRANSF_SALDO_INSUFICIENTE -5
#define TRANSF_VALOR_INVALIDO -6
#define TRANSF_MESMA_CONTA -7

int transferir(HashTable *ht, Grafo *g, int idOrigem, int idDestino, float valor);

// ATM / Localizacao
void inicializar_grafo_local(void);
int local_para_indice(char local[]);
char* indice_para_local(int idx);
int bfs_atm_mais_proximo(int origem, ATM atms[], int qtd_atms);
void admin_criar_atm(ATM atms[], int *qtd_atms);
void admin_adicionar_montante_atm(ATM atms[], int qtd_atms);
void admin_consultar_atms(ATM atms[], int qtd_atms);
int cliente_listar_atms_com_dinheiro(ATM atms[], int qtd_atms);
void cliente_levantamento_atm(ATM atms[], int qtd_atms, HashTable *ht, int idLogado);
void cliente_menu_atm_proximo(ATM atms[], int qtd_atms, HashTable *ht, int idLogado);


#endif // ISPAY_H
