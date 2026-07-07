#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "ispay.h"

int login(HashTable *ht, int *idLogado)
{
    if (!ht)
    {
        printf("Hash Table Inexistente\n");
        return LOGIN_INVALIDO;
    }

    char nome[50], senha[20];
    int i;

    printf("Nome: ");
    scanf("%49s", nome);

    printf("Senha: ");
    scanf("%19s", senha);
    
    system("cls");


    for(i = 0; i < TAM; i++)
    {
        Lista_Cliente *aux = ht->tabela[i];

        while(aux != NULL)
        {
            if(strcmp(aux->usuario.nome,nome)==0 &&
               strcmp(aux->usuario.senha,senha)==0)
            {

                if(strcmp(aux->usuario.estado_conta,"encerrada")==0)
                {
                    printf("\nConta encerrada!\n");
                    return LOGIN_ENCERRADO;
                }


                if(strcmp(aux->usuario.estado_conta,"inativo")==0)
                {
                    printf("\nConta bloqueada!\n");
                    return LOGIN_BLOQUEADO;
                }


                if(idLogado != NULL)
                    *idLogado = aux->usuario.id;


                return aux->usuario.nivel;
            }

            aux = aux->prox;
        }
    }


    return LOGIN_INVALIDO;
}
int idExiste(HashTable *ht, int id)
{
    if (!ht)
    {
        printf("Hash Table Inexistente");
        return 0;
    }
    int i;
    for (i = 0; i < TAM; i++)
    {
        // aux recebe o endereco do primeiro no da lista encadeada na posicao i da tabela hash
        Lista_Cliente *aux = ht->tabela[i];

        while (aux != NULL)
        {
            if (aux->usuario.id == id)
            {
                return 1; // existe
            }
            aux = aux->prox;
        }
    }
    return 0; // nao existe
}

int gerarIdUnico(HashTable *ht)
{
    if (!ht)
    {
        printf("Hash Table Inexistente");
        return 0;
    }

    int id;

    do
    {
        id = rand() % 999;
    } while (idExiste(ht, id));

    return id;
}

//gerar numero de conta

int Nconta_Existe(HashTable *ht, char iban[])
{
    if (!ht)
    {
        printf("Hash Table Inexistente\n");
        return 0;
    }

    int i;
    for (i = 0; i < TAM; i++)
    {
        Lista_Cliente *aux = ht->tabela[i];

        while(aux != NULL)
        {
            if(strcmp(aux->usuario.iban, iban) == 0)
            {
                return 1; // IBAN já existe
            }

            aux = aux->prox;
        }
    }

    return 0; // IBAN não existe
}

void gerarIbanUnico(HashTable *ht, char iban[])
{
    if (!ht)
    {
        printf("Hash Table Inexistente");
    }
    
    int i;
    do {
	 for(i = 0; i < 21; i++)
        {
            iban[i] = (rand() % 10) + '0';
        }

        iban[21] = '\0';


    }while(Nconta_Existe(ht, iban));
}



void inserirUsuario(HashTable *ht, User usuario)
{

    if (ht == NULL)
    {
        printf("Hash Table inexistente!\n");
        return;
    }

    // 1. Gravar primeiro no ficheiro
    FILE *f = fopen("db.txt", "a");

    if (f == NULL)
    {
        printf("Erro ao abrir o ficheiro!\n");
        return;
    }

    if (fprintf(f, "%d %s %s %s %d %s %s %.2f\n",
                usuario.id,
                usuario.nome,
                usuario.senha,
				usuario.iban,
                usuario.nivel,
                usuario.estado_conta,
                usuario.tel,
                usuario.saldo) < 0)
    {
        printf("Erro ao gravar o utilizador!\n");
        fclose(f);
        return;
    }

    fclose(f);

    // inserir na Hash Table
    int indice = usuario.id % TAM;

    Lista_Cliente *novo = malloc(sizeof(Lista_Cliente));

    if (novo == NULL)
    {
        printf("Erro ao alocar memória!\n");
        return;
    }

    novo->usuario = usuario;
    novo->prox = ht->tabela[indice];
    ht->tabela[indice] = novo;

    printf("Cliente inserido com sucesso!\n");
}

void inicializarHashTable(HashTable *ht)
{
    if (!ht)
    {
        printf("Hash Table Inexistente");
        return;
    }

    int i;
    for (i = 0; i < TAM; i++)
    {
        ht->tabela[i] = NULL; // inicializa cada posicao da tabela hash como null
    }

    load_db(ht);
}

//carrega a base de dados para a ht
void load_db(HashTable *ht)
{
    FILE *f = fopen("db.txt", "r");
    if (f == NULL)
    {
        printf("Ficheiro nao encontrado. A iniciar vazio.\n");
        return;
    }

    User u;

    while (fscanf(f, "%d %s %s %s %d %s %s %f",
                  &u.id,
                  u.nome,
                  u.senha,
                  u.iban,
                  &u.nivel,
                  u.estado_conta,
                  u.tel,
                  &u.saldo) == 8)
    {
        int indice = u.id % TAM;

        Lista_Cliente *novo = malloc(sizeof(Lista_Cliente));

        if (novo == NULL)
        {
            printf("Erro ao alocar memoria!\n");
            continue;
        }

        novo->usuario = u;
        novo->prox = ht->tabela[indice];

        ht->tabela[indice] = novo;
    }

    fclose(f);
}

//carrega toda ht para o ficheiro novamente
void save_db(HashTable *ht)
{
    FILE *f = fopen("db.txt", "w");

    if (f == NULL)
    {
        printf("Erro ao abrir o ficheiro!\n");
        return;
    }

    int i;
    for (i = 0; i < TAM; i++)
    {
        Lista_Cliente *aux = ht->tabela[i];

        while (aux != NULL)
        {
            fprintf(f, "%d %s %s %s %d %s %s %.2f\n",
                    aux->usuario.id,
                    aux->usuario.nome,
                    aux->usuario.senha,
                    aux->usuario.iban,
                    aux->usuario.nivel,
                    aux->usuario.estado_conta,
                    aux->usuario.tel,
                    aux->usuario.saldo);

            aux = aux->prox;
        }
    }

    fclose(f);
}


void tolowercase(char *nome)
{
    int i;
    for (i = 0; nome[i] != '\0'; i++)
    {
        nome[i] = tolower(nome[i]);
    }
}

int procurar_user(HashTable *ht, char nome[])
{
    if (!ht)
    {
        printf("Hash Table Inexistente");
        return 0;
    }

    int i, count = 0;

    char nomePesquisa[100];

	strcpy(nomePesquisa,nome);
	
	tolowercase(nomePesquisa);

    for (i = 1; i < TAM; i++)
    {
        // aux recebe o endereco do primeiro no da lista encadeada na posicao i da tabela hash
        Lista_Cliente *aux = ht->tabela[i];

        while (aux != NULL)
        {
            
            char nomeTemp[100]; // cria uma copia do nome do usuario para comparacao
            strcpy(nomeTemp, aux->usuario.nome);

            tolowercase(nomeTemp);

            if (strcmp(nomeTemp, nomePesquisa) == 0 && aux->usuario.nivel == 2 &&
                (strcmp(aux->usuario.estado_conta, "ativo") == 0 || strcmp(aux->usuario.estado_conta, "inativo") == 0) && aux->usuario.id != 0)
            {

                printf("\nID: %d\n", aux->usuario.id);
                printf("Nome: %s\n", aux->usuario.nome);
                printf("Telefone: %s\n", aux->usuario.tel);
                printf("Estado: %s\n", aux->usuario.estado_conta);

                count++;
            }

            aux = aux->prox;
        }
    }

    return count;
}

int encerrar_conta(HashTable *ht, int id)
{
    if (!ht)
    {
        printf("Hash Table Inexistente");
        return 0;
    }

    int indice = id % TAM;
    Lista_Cliente *aux = ht->tabela[indice];

    while (aux != NULL)
    {
        if (aux->usuario.id == id && aux->usuario.id != 0)
        {
            // Se a conta já estiver encerrada
            if (strcmp(aux->usuario.estado_conta, "encerrada") == 0)
            {
                printf("Esta conta ja esta encerrada!\n");
                return 0;
            }

            // Se houver saldo positivo
            if (aux->usuario.saldo > 0)
            {
                printf("O cliente deve retirar o dinheiro antes de encerrar a conta.\n");
                return 0;
            }

            // Se houver saldo negativo
            if (aux->usuario.saldo < 0)
            {
                printf("O cliente deve regularizar o saldo antes de encerrar a conta.\n");
                return 0;
            }

            // Encerrar conta
            strcpy(aux->usuario.estado_conta, "encerrada");
            
            save_db(ht);

            printf("Conta encerrada com sucesso!\n");
            return 1;
        }

        aux = aux->prox;
    }
    
    

    printf("ID nao encontrado.\n");
    return 0;
}

//desativar conta
int desativar_conta(HashTable *ht, int id)
{
    if (ht == NULL)
    {
        printf("Hash Table inexistente!\n");
        return 0;
    }

    int indice = id % TAM;

    Lista_Cliente *aux = ht->tabela[indice];

    while (aux != NULL)
    {
        if (aux->usuario.id == id && aux->usuario.id != 0)
        {
            if (strcmp(aux->usuario.estado_conta, "encerrada") == 0)
            {
                printf("Esta conta esta encerrada!\n");
                return 0;
            }

            if (strcmp(aux->usuario.estado_conta, "inativo") == 0)
            {
                printf("Conta inativa!\n");
                return 0;
            }

            strcpy(aux->usuario.estado_conta, "inativo");
            
            save_db(ht);

            printf("Conta bloqueada com sucesso!\n");
            return 1;
        }

        aux = aux->prox;
    }

    printf("ID nao encontrado.\n");
    return 0;
}

int desbloquear_conta(HashTable *ht, int id)
{
    if (ht == NULL)
    {
        printf("Hash Table inexistente!\n");
        return 0;
    }

    int indice = id % TAM;
    Lista_Cliente *aux = ht->tabela[indice];

    while (aux != NULL)
    {
        if (aux->usuario.id == id && aux->usuario.id != 0)
        {
            if (strcmp(aux->usuario.estado_conta, "encerrada") == 0)
            {
                printf("Esta conta esta encerrada! Nao pode ser reativada.\n");
                return 0;
            }

            if (strcmp(aux->usuario.estado_conta, "ativo") == 0)
            {
                printf("Esta conta ja esta ativa.\n");
                return 0;
            }

            strcpy(aux->usuario.estado_conta, "ativo");

            save_db(ht);

            printf("Conta desbloqueada com sucesso!\n");
            return 1;
        }

        aux = aux->prox;
    }

    printf("ID nao encontrado.\n");
    return 0;
}


void listaUsuarios(HashTable *ht)
{
    if (!ht)
    {
        printf("Hash Table Inexistente");
        return;
    }

    int i;
    for (i = 1; i < TAM; i++)
    {
        Lista_Cliente *aux = ht->tabela[i];
        while (aux)
        {
            printf("Numero de Contas: %d\n", aux->usuario.id);
            printf("Nome: %s\n", aux->usuario.nome);
            printf("Coordenadas Bancarias: %s\n", aux->usuario.iban);
            printf("Tel: %s\n", aux->usuario.tel);
            printf("Estado de Conta: %s\n", aux->usuario.estado_conta);
            
            aux = aux->prox;
        }
    }
    return;
}


Lista_Cliente* depositarMoney(HashTable *ht, int id, float montante)
{
    if (!ht)
    {
        printf("Hash Table Inexistente");
        return NULL;
    }
    
    if (montante <= 0)
    {
        printf("Montante invalido");
        return NULL;
    }

    int indice = id % TAM;
    
    Lista_Cliente *aux = ht->tabela[indice];
    
    while (aux)
    {
        if (aux->usuario.id == id)
        {
            if (strcmp(aux->usuario.estado_conta, "inativo") == 0 || strcmp(aux->usuario.estado_conta, "encerrada") == 0)
            {
                printf("Operacao invalida!\n");
                return NULL;
            }
            aux->usuario.saldo += montante;
            save_db(ht);
            return aux;
        }
        aux = aux->prox;
    }
    return NULL;	
}

Lista_Cliente* levantarMoney(HashTable *ht, int id, float montante)
{
    if (!ht)
    {
        printf("Hash Table Inexistente");
        return NULL;
    }

    if (montante <= 0)
    {
        printf("Montante invalido");
        return NULL;
    }

    int indice = id % TAM;
    
    Lista_Cliente *aux = ht->tabela[indice];
    while (aux)
    {
        if (aux->usuario.id == id)
        {
            if (strcmp(aux->usuario.estado_conta, "inativo") == 0 || strcmp(aux->usuario.estado_conta, "encerrada") == 0)
            {
                printf("Operacao invalida!\n");
                return NULL;
            }
            if (montante > aux->usuario.saldo)
            {
                printf("Saldo Insuficiente!\n");
                return NULL;
            }
            if (aux->usuario.saldo < 0)
            {
                printf("Saldo negativo!\n");
                return NULL;
            }
            aux->usuario.saldo -= montante;
            save_db(ht);
            return aux;
        }
        aux = aux->prox;
    }
    return NULL;	
}

Lista_Cliente* consultar(HashTable *ht, int id)
{
    if (!ht)
    {
        printf("Hash Table Inexistente\n");
        return NULL;
    }
    int indice = id % TAM;

    Lista_Cliente *aux = ht->tabela[indice];

    while (aux)
    {
        if (aux->usuario.id == id)
        {
            return aux;
        }
        aux = aux->prox;
    }
    return NULL;
}



Lista_Cliente *buscar_usuario_por_id(HashTable *ht, int id)
{
    if (!ht)
    {
        printf("Hash Table Inexistente");
        return NULL;
    }

    // exactamente a mesma função de dispersão (hash) usada em inserirUsuario():
    // tem de ser SEMPRE a mesma, senão procuramos no balde errado.
    int indice = id % TAM;

    Lista_Cliente *aux = ht->tabela[indice];

    while (aux != NULL)
    {
        if (aux->usuario.id == id && aux->usuario.id != 0)
        {
            printf("Usuario encontrado!\n");
            return aux; // encontrado -> devolvemos o NÓ, não só um booleano
        }
        aux = aux->prox;
    }

    return NULL; // nao encontrado
}

Lista_Cliente *buscar_usuario_por_iban(HashTable *ht, char iban[])
{
    if (!ht)
    {
        printf("Hash Table Inexistente");
        return NULL;
    }

    int i;
    for (i = 0; i < TAM; i++)
    {
        Lista_Cliente *aux = ht->tabela[i];
        while (aux != NULL)
        {
            if (strcmp(aux->usuario.iban, iban) == 0 && aux->usuario.id != 0)
            {
                return aux;
            }
            aux = aux->prox;
        }
    }

    return NULL;
}

int transferir(HashTable *ht, Grafo *g, int idOrigem, int idDestino, float valor)
{
    if (!ht)
    {
        printf("Hash Table Inexistente");
        return TRANSF_ORIGEM_INEXISTENTE;
    }

    if (idOrigem == idDestino)
    {
        printf("Nao pode transferir para a propria conta!\n");
        return TRANSF_MESMA_CONTA;
    }

    if (valor <= 0)
    {
        printf("Valor de transferencia invalido!\n");
        return TRANSF_VALOR_INVALIDO;
    }

  
    Lista_Cliente *origem = buscar_usuario_por_id(ht, idOrigem);
    if (origem == NULL)
    {
        printf("Conta de origem (ID %d) nao encontrada!\n", idOrigem);
        return TRANSF_ORIGEM_INEXISTENTE;
    }

    Lista_Cliente *destino = buscar_usuario_por_id(ht, idDestino);
    if (destino == NULL)
    {
        printf("Conta de destino (ID %d) nao encontrada!\n", idDestino);
        return TRANSF_DESTINO_INEXISTENTE;
    }

  
    if (strcmp(origem->usuario.estado_conta, "ativo") != 0)
    {
        printf("A sua conta nao esta activa. Transferencia recusada.\n");
        return TRANSF_ORIGEM_INATIVA;
    }

    if (strcmp(destino->usuario.estado_conta, "ativo") != 0)
    {
        printf("A conta de destino nao esta activa. Transferencia recusada.\n");
        return TRANSF_DESTINO_INATIVA;
    }

 
    if (origem->usuario.saldo < valor)
    {
        printf("Saldo insuficiente! Saldo actual: %.2f Kz\n", origem->usuario.saldo);
        return TRANSF_SALDO_INSUFICIENTE;
    }

  
    origem->usuario.saldo -= valor;
    destino->usuario.saldo += valor;

 
    save_db(ht);

 
    if (g != NULL)
    {
        grafo_adicionar_transferencia(g, idOrigem, idDestino, valor);
        grafo_salvar(g);
    }

    printf("\nTransferencia realizada com sucesso!\n");
    printf("  De:   ID %d (%s) | novo saldo: %.2f Kz\n", origem->usuario.id, origem->usuario.nome, origem->usuario.saldo);
    printf("  Para: ID %d (%s) | \n", destino->usuario.id, destino->usuario.nome);

    return TRANSF_OK;
}


void grafo_inicializar(Grafo *g)
{
    if (!g)
        return;

    int i;
    for (i = 0; i < MAX_VERTICES; i++)
    {
        g->vertices[i].existe = 0;
        g->vertices[i].arestas = NULL;
    }
}

void grafo_adicionar_transferencia(Grafo *g, int origem, int destino, float valor)
{
    if (!g)
        return;
    if (origem < 0 || origem >= MAX_VERTICES || destino < 0 || destino >= MAX_VERTICES)
        return;

    // marca os dois vertices como participantes da rede
    g->vertices[origem].existe = 1;
    g->vertices[destino].existe = 1;

    // procura se ja existe uma aresta origem -> destino
    Aresta *aux = g->vertices[origem].arestas;
    while (aux != NULL)
    {
        if (aux->destino == destino)
        {
            // rota ja existe: apenas engordamos o peso (nao duplicamos a aresta)
            aux->peso_total += valor;
            aux->quantidade += 1;
            return;
        }
        aux = aux->prox;
    }

    Aresta *nova = (Aresta *)malloc(sizeof(Aresta));
    if (nova == NULL)
    {
        printf("Erro ao alocar memoria para aresta!\n");
        return;
    }

    nova->destino = destino;
    nova->peso_total = valor;
    nova->quantidade = 1;
    nova->prox = g->vertices[origem].arestas;
    g->vertices[origem].arestas = nova;
}

// o BFS determina se existe algum caminho direto ou indireto da origem até o destino

int grafo_existe_caminho(Grafo *g, int origem, int destino)
{
    if (!g)
        return 0;
    if (origem < 0 || origem >= MAX_VERTICES || destino < 0 || destino >= MAX_VERTICES)
        return 0;
    if (!g->vertices[origem].existe)
        return 0;

    int visitado[MAX_VERTICES] = {0};
    int fila[MAX_VERTICES];
    int inicio = 0, fim = 0;

    fila[fim++] = origem;
    visitado[origem] = 1;

    while (inicio < fim)
    {
        int atual = fila[inicio++];

        if (atual == destino)
        {
            return 1;
        }

        Aresta *aux = g->vertices[atual].arestas;
        while (aux != NULL)
        {
            if (!visitado[aux->destino])
            {
                visitado[aux->destino] = 1;
                fila[fim++] = aux->destino;
            }
            aux = aux->prox;
        }
    }

    return 0;
}

// DFS auxiliar: percorre a partir de "atual", tentando voltar a "alvo"
static int dfs_ciclo(Grafo *g, int atual, int alvo, int *visitado)
{
    Aresta *aux = g->vertices[atual].arestas;

    while (aux != NULL)
    {
        if (aux->destino == alvo)
        {
            return 1; // achou caminho de volta -> existe ciclo
        }

        if (!visitado[aux->destino])
        {
            visitado[aux->destino] = 1;
            if (dfs_ciclo(g, aux->destino, alvo, visitado))
            {
                return 1;
            }
        }

        aux = aux->prox;
    }

    return 0;
}

// DFS identifica se o dinheiro saiu da origem, segiu uma roda de transferências e eno final voltou para a origem

int grafo_tem_ciclo_a_partir(Grafo *g, int origem)
{
    if (!g)
        return 0;
    if (origem < 0 || origem >= MAX_VERTICES)
        return 0;
    if (!g->vertices[origem].existe)
        return 0;

    int visitado[MAX_VERTICES] = {0};
    visitado[origem] = 1;

    return dfs_ciclo(g, origem, origem, visitado);
}

void grafo_imprimir_rede(Grafo *g)
{
    if (!g)
        return;

    printf("\n===== REDE DE TRANSFERENCIAS =====\n");

    int i, houve_alguma = 0;
    for (i = 0; i < MAX_VERTICES; i++)
    {
        if (g->vertices[i].existe && g->vertices[i].arestas != NULL)
        {
            houve_alguma = 1;
            Aresta *aux = g->vertices[i].arestas;
            while (aux != NULL)
            {
                printf("Cliente %d --> Cliente %d | Total: %.2f Kz (%d transferencia(s))\n",
                       i, aux->destino, aux->peso_total, aux->quantidade);
                aux = aux->prox;
            }
        }
    }

    if (!houve_alguma)
    {
        printf("Ainda nao ha transferencias registadas na rede.\n");
    }
}

void grafo_ranking_volume(Grafo *g, int top_n)
{
    if (!g)
        return;

    EntradaRanking ranking[MAX_VERTICES];
    int total = 0;

    int i;
    for (i = 0; i < MAX_VERTICES; i++)
    {
        if (g->vertices[i].existe)
        {
            float soma = 0;
            Aresta *aux = g->vertices[i].arestas;
            while (aux != NULL)
            {
                soma += aux->peso_total;
                aux = aux->prox;
            }

            if (soma > 0)
            {
                ranking[total].id = i;
                ranking[total].volume_total = soma;
                total++;
            }
        }
    }

    // aqui calculamos o maior maior volume para o menor
    int j;
    for (i = 0; i < total - 1; i++)
    {
        for (j = i + 1; j < total; j++)
        {
            if (ranking[j].volume_total > ranking[i].volume_total)
            {
                EntradaRanking temp = ranking[i];
                ranking[i] = ranking[j];
                ranking[j] = temp;
            }
        }
    }

    printf("\n===== RANKING DE VOLUME ENVIADO =====\n");
    if (total == 0)
    {
        printf("Sem dados suficientes para ranking.\n");
        return;
    }

    int limite = (top_n < total) ? top_n : total;
    for (i = 0; i < limite; i++)
    {
        printf("%dº lugar: Cliente %d | Total enviado: %.2f Kz\n",
               i + 1, ranking[i].id, ranking[i].volume_total);
    }
}

void grafo_salvar(Grafo *g)
{
    if (!g) return;

    FILE *f = fopen("grafo.txt", "w");
    if (f == NULL) return;

    int i;
    for (i = 0; i < MAX_VERTICES; i++)
    {
        if (g->vertices[i].existe)
        {
            Aresta *aux = g->vertices[i].arestas;
            while (aux != NULL)
            {
                fprintf(f, "%d %d %.2f %d\n", i, aux->destino, aux->peso_total, aux->quantidade);
                aux = aux->prox;
            }
        }
    }

    fclose(f);
}

void grafo_carregar(Grafo *g)
{
    if (!g) return;

    FILE *f = fopen("grafo.txt", "r");
    if (f == NULL) return;

    int origem, destino, qtd;
    float peso;

    while (fscanf(f, "%d %d %f %d", &origem, &destino, &peso, &qtd) == 4)
    {
        if (origem < 0 || origem >= MAX_VERTICES || destino < 0 || destino >= MAX_VERTICES)
            continue;

        g->vertices[origem].existe = 1;
        g->vertices[destino].existe = 1;

        Aresta *nova = malloc(sizeof(Aresta));
        if (nova == NULL) continue;

        nova->destino = destino;
        nova->peso_total = peso;
        nova->quantidade = qtd;
        nova->prox = g->vertices[origem].arestas;
        g->vertices[origem].arestas = nova;
    }

    fclose(f);
}

void grafo_historico_cliente(Grafo *g, int idCliente)
{
    if (!g) return;

    printf("\n===== HISTORICO DE TRANSFERENCIAS =====\n");

    int i, encontrou = 0;
    for (i = 0; i < MAX_VERTICES; i++)
    {
        if (g->vertices[i].existe && g->vertices[i].arestas != NULL)
        {
            Aresta *aux = g->vertices[i].arestas;
            while (aux != NULL)
            {
                if (i == idCliente || aux->destino == idCliente)
                {
                    encontrou = 1;
                    if (i == idCliente)
                        printf("  Enviou para ID %d: %.2f Kz (%d vez(es))\n",
                               aux->destino, aux->peso_total, aux->quantidade);
                    else
                        printf("  Recebeu de ID %d: %.2f Kz (%d vez(es))\n",
                               i, aux->peso_total, aux->quantidade);
                }
                aux = aux->prox;
            }
        }
    }

    if (!encontrou)
        printf("  Nenhuma transferencia encontrada.\n");
}

void grafo_destruir(Grafo *g)
{
    if (!g)
        return;

    int i;
    for (i = 0; i < MAX_VERTICES; i++)
    {
        Aresta *aux = g->vertices[i].arestas;
        while (aux != NULL)
        {
            Aresta *temp = aux;
            aux = aux->prox;
            free(temp);
        }
        g->vertices[i].arestas = NULL;
    }
}


int grafo_local[MAX_LOCAIS][MAX_LOCAIS];
char *nomes_locais[MAX_LOCAIS] = {
    "Kilamba", "Camama", "Benfica", "Futungo", "Talatona", "Vila de Gamek"
};

void inicializar_grafo_local(void)
{
    int i, j;
    for (i = 0; i < MAX_LOCAIS; i++)
        for (j = 0; j < MAX_LOCAIS; j++)
            grafo_local[i][j] = 0;

    grafo_local[0][1] = 1; grafo_local[1][0] = 1;
    grafo_local[0][2] = 1; grafo_local[2][0] = 1;
    grafo_local[2][3] = 1; grafo_local[3][2] = 1;
    grafo_local[2][4] = 1; grafo_local[4][2] = 1;
    grafo_local[4][3] = 1; grafo_local[3][4] = 1;
    grafo_local[4][5] = 1; grafo_local[5][4] = 1;
    grafo_local[4][1] = 1; grafo_local[1][4] = 1;
}

int local_para_indice(char local[])
{
    int i;
    char temp[30];
    strcpy(temp, local);
    tolowercase(temp);

    for (i = 0; i < MAX_LOCAIS; i++)
    {
        char nome[30];
        strcpy(nome, nomes_locais[i]);
        tolowercase(nome);
        if (strcmp(temp, nome) == 0)
            return i;
    }
    return -1;
}

char* indice_para_local(int idx)
{
    if (idx < 0 || idx >= MAX_LOCAIS)
        return "Desconhecido";
    return nomes_locais[idx];
}

int bfs_atm_mais_proximo(int origem, ATM atms[], int qtd_atms)
{
    if (origem < 0 || origem >= MAX_LOCAIS) return -1;

    int visitado[MAX_LOCAIS] = {0};
    int fila[MAX_LOCAIS];
    int inicio = 0, fim = 0;

    fila[fim++] = origem;
    visitado[origem] = 1;

    while (inicio < fim)
    {
        int atual = fila[inicio++];

        if (atual != origem)
        {
            int i;
            for (i = 0; i < qtd_atms; i++)
            {
                if (atms[i].ativo && strcmp(atms[i].local, nomes_locais[atual]) == 0 && atms[i].montante > 0)
                    return atual;
            }
        }

        int i;
        for (i = 0; i < MAX_LOCAIS; i++)
        {
            if (grafo_local[atual][i] && !visitado[i])
            {
                visitado[i] = 1;
                fila[fim++] = i;
            }
        }
    }

    return -1;
}

void admin_criar_atm(ATM atms[], int *qtd_atms)
{
    if (*qtd_atms >= MAX_ATMS)
    {
        printf("Limite maximo de ATMs atingido!\n");
        return;
    }

    char local[30];
    float montante;

    printf("Localizacao do ATM (Kilamba, Camama, Benfica, Futungo, Talatona, Vila de Gamek): ");
    scanf("%29s", local);

    if (local_para_indice(local) == -1)
    {
        printf("Localizacao invalida!\n");
        return;
    }

    int i;
    for (i = 0; i < *qtd_atms; i++)
    {
        if (atms[i].ativo && strcmp(atms[i].local, local) == 0)
        {
            printf("Ja existe um ATM nesta localizacao.\n");
            return;
        }
    }

    printf("Montante inicial: ");
    if (scanf("%f", &montante) != 1)
    {
        limpar_buffer();
        return;
    }

    if (montante < 0)
    {
        printf("Montante invalido!\n");
        return;
    }

    strcpy(atms[*qtd_atms].local, local);
    atms[*qtd_atms].montante = montante;
    atms[*qtd_atms].ativo = 1;
    (*qtd_atms)++;

    atms_salvar(atms, *qtd_atms);

    printf("ATM criado com sucesso em %s com %.2f Kz!\n", local, montante);
}

void admin_adicionar_montante_atm(ATM atms[], int qtd_atms)
{
    if (qtd_atms == 0)
    {
        printf("Nenhum ATM cadastrado.\n");
        return;
    }

    printf("\nATMs existentes:\n");
    int i;
    for (i = 0; i < qtd_atms; i++)
    {
        if (atms[i].ativo)
            printf("%d- %s (Montante: %.2f Kz)\n", i + 1, atms[i].local, atms[i].montante);
    }

    int escolha;
    printf("Selecione o ATM: ");
    if (scanf("%d", &escolha) != 1)
    {
        limpar_buffer();
        return;
    }

    if (escolha < 1 || escolha > qtd_atms || !atms[escolha - 1].ativo)
    {
        printf("Opcao invalida!\n");
        return;
    }

    float montante;
    printf("Montante a adicionar: ");
    if (scanf("%f", &montante) != 1)
    {
        limpar_buffer();
        return;
    }

    if (montante <= 0)
    {
        printf("Montante invalido!\n");
        return;
    }

    atms[escolha - 1].montante += montante;
    atms_salvar(atms, qtd_atms);
    printf("Montante adicionado! Novo saldo do ATM %s: %.2f Kz\n", atms[escolha - 1].local, atms[escolha - 1].montante);
}

void admin_consultar_atms(ATM atms[], int qtd_atms)
{
    if (qtd_atms == 0)
    {
        printf("Nenhum ATM cadastrado.\n");
        return;
    }

    printf("\n=== MONTANTE DOS ATMs ===\n");
    int i;
    for (i = 0; i < qtd_atms; i++)
    {
        if (atms[i].ativo)
            printf("  %s: %.2f Kz\n", atms[i].local, atms[i].montante);
    }
}

int cliente_listar_atms_com_dinheiro(ATM atms[], int qtd_atms)
{
    int encontrou = 0;
    printf("\n=== ATMs COM DINHEIRO ===\n");
    int i;
    for (i = 0; i < qtd_atms; i++)
    {
        if (atms[i].ativo && atms[i].montante > 0)
        {
            printf("  %s\n", atms[i].local);
            encontrou = 1;
        }
    }

    if (!encontrou)
        printf("Nao existem ATMs com dinheiro disponivel.\n");

    return encontrou;
}

void cliente_levantamento_atm(ATM atms[], int qtd_atms, HashTable *ht, int idLogado)
{
    if (qtd_atms == 0)
    {
        printf("Nenhum ATM disponivel.\n");
        return;
    }

    printf("\n=== LEVANTAMENTO NO ATM ===\n");

    int i, opcoes[MAX_ATMS], qtd_opcoes = 0;
    for (i = 0; i < qtd_atms; i++)
    {
        if (atms[i].ativo && atms[i].montante > 0)
        {
            opcoes[qtd_opcoes] = i;
            qtd_opcoes++;
            printf("%d- %s\n", qtd_opcoes, atms[i].local);
        }
    }

    if (qtd_opcoes == 0)
    {
        printf("Nenhum ATM com dinheiro disponivel.\n");
        return;
    }

    int escolha;
    printf("Selecione o ATM: ");
    if (scanf("%d", &escolha) != 1)
    {
        limpar_buffer();
        return;
    }

    if (escolha < 1 || escolha > qtd_opcoes)
    {
        printf("Opcao invalida!\n");
        return;
    }

    int idx = opcoes[escolha - 1];

    Lista_Cliente *cliente = consultar(ht, idLogado);
    if (cliente == NULL)
    {
        printf("Conta nao encontrada!\n");
        return;
    }

    if (strcmp(cliente->usuario.estado_conta, "ativo") != 0)
    {
        printf("A sua conta nao esta activa.\n");
        return;
    }

    float valor;
    printf("Valor a levantar: ");
    if (scanf("%f", &valor) != 1)
    {
        limpar_buffer();
        return;
    }

    if (valor <= 0)
    {
        printf("Valor invalido!\n");
        return;
    }

    if (valor > cliente->usuario.saldo)
    {
        printf("Saldo insuficiente! Saldo actual: %.2f Kz\n", cliente->usuario.saldo);
        return;
    }

    if (valor > atms[idx].montante)
    {
        printf("ATM sem dinheiro suficiente.\n");
        return;
    }

    cliente->usuario.saldo -= valor;
    atms[idx].montante -= valor;
    save_db(ht);
    atms_salvar(atms, qtd_atms);

    printf("Levantamento realizado com sucesso!\n");
    printf("  ATM %s\n", atms[idx].local);
    printf("  Seu saldo: %.2f Kz\n", cliente->usuario.saldo);
}

void cliente_menu_atm_proximo(ATM atms[], int qtd_atms, HashTable *ht, int idLogado)
{
    char local[30];

    printf("Digite a sua localizacao (Kilamba, Camama, Benfica, Futungo, Talatona, Vila de Gamek): ");
    scanf("%29s", local);

    int idx_local = local_para_indice(local);
    if (idx_local == -1)
    {
        printf("Nao existe nenhum ATM nessa zona.\n");
        return;
    }

    int op = -1;
    do
    {
        printf("\n=== MENU ATM ===\n");
        printf("1- Procurar ATM mais proximo\n");
        printf("2- Fazer Levantamento\n");
        printf("0- Voltar\n");
        printf("Opcao: ");
        if (scanf("%d", &op) != 1)
        {
            limpar_buffer();
            op = -1;
        }

        switch (op)
        {
        case 1:
        {
            int mais_prox = bfs_atm_mais_proximo(idx_local, atms, qtd_atms);
            if (mais_prox == -1)
                printf("\nNenhum ATM com dinheiro encontrado na rede.\n");
            else
                printf("\nATM mais proximo: %s\n", nomes_locais[mais_prox]);
            break;
        }
        case 2:
            cliente_levantamento_atm(atms, qtd_atms, ht, idLogado);
            break;
        case 0:
            printf("Voltando...\n");
            break;
        default:
            printf("Opcao invalida!\n");
        }

        if (op != 0)
        {
            printf("\nPrima ENTER para continuar...");
            getchar();
            getchar();
            system("cls");
        }

    } while (op != 0);
}

void atms_salvar(ATM atms[], int qtd_atms)
{
    FILE *f = fopen("atms.txt", "w");
    if (f == NULL) return;

    int i;
    for (i = 0; i < qtd_atms; i++)
    {
        if (atms[i].ativo)
            fprintf(f, "%s %.2f\n", atms[i].local, atms[i].montante);
    }
    fclose(f);
}

void atms_carregar(ATM atms[], int *qtd_atms)
{
    FILE *f = fopen("atms.txt", "r");
    if (f == NULL) return;

    *qtd_atms = 0;
    while (*qtd_atms < MAX_ATMS && fscanf(f, "%29s %f", atms[*qtd_atms].local, &atms[*qtd_atms].montante) == 2)
    {
        atms[*qtd_atms].ativo = 1;
        (*qtd_atms)++;
    }
    fclose(f);
}
