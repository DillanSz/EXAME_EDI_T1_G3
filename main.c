#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "ispay.c"

void limpar_buffer()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}



void imprimeMenuAdmin()
{
    printf("\n\n======== ISPay Wallet! ========\n");
    printf("======== Bem-vindo Admin ========\n");
    printf("1- Criar Conta Bancaria Cliente\n");
    printf("2- Consultar Informacoes Clientes Cadastrados\n");
    printf("3- Gerir ATMs\n"); 
    printf("4- Fechar Conta Bancaria Cliente\n");
    printf("5- Bloquear Conta Bancaria Cliente\n");
    printf("6- Desbloquear Conta Bancaria Cliente\n");
    printf("7- Relatorio de Rede de Transferencias\n"); 
    printf("8- Terminar Sessao\n");
    printf("0- Fechar o Programa\n");
    printf("Opcao: ");
}

void imprimeMenuUser()
{
    printf("\n======== ISPay Wallet! ========\n");
    printf("======== Bem-vindo User ========\n");
    printf("1- Deposito\n");
    printf("2- Levantamento\n");
    printf("3- Tranferencias\n");
    printf("4- Consultas\n");
    printf("5- ATMs\n");
    printf("6- Terminar Sessao\n");
    printf("0- Fechar o Programa\n");
    printf("Opcao: ");
}

void imprimeConsultar()
{
    printf("\n======== ISPay Wallet! ========\n");
    printf("======== Consultas ========\n");
    printf("1- Saldo da Conta\n");
    printf("2- IBAN\n");
    printf("3- Historico de Transferencias\n");
    printf("4- ATMs Com Dinheiro\n");
    printf("0- Voltar\n");
    printf("Opcao: ");
}

int main()
{
    HashTable ht;
    inicializarHashTable(&ht);

    Grafo grafo;
    grafo_inicializar(&grafo);
    grafo_carregar(&grafo);

    ATM atms[MAX_ATMS];
    int qtd_atms = 0;
    inicializar_grafo_local();

    User usuario;

    int id;
    char nome[100];

    int opcao = -1;
    int acesso;
    int idLogado = -1;

    srand(time(NULL)); // Aqui estamos a gerar numeros aleatórios

    do
    {
        opcao = -1;
        printf("===== Bem Vindo ao ISPay! ======\n");
        printf("** Faca o seu login **\n\n");
        acesso = login(&ht, &idLogado);

        if (acesso == 1)
        {
            while (opcao != 8 && opcao != 0)
            {
                imprimeMenuAdmin();
                if (scanf("%d", &opcao) != 1)
                {
                    limpar_buffer();
                    opcao = -1;
                }
                printf("\n");

                switch (opcao)
                {
                case 0:
                    printf("Saindo do programa...\n");
                    break;
                case 8:
                    printf("Terminando sessao...\n");

                    idLogado = -1;  

                    getchar();
                    getchar();
                    system("cls");
                    break;

                case 1:
                    id = gerarIdUnico(&ht);
                    printf("ID gerado: %d\n", id);

                    usuario.id = id;

                    printf("Digite o nome do cliente: ");
                    scanf("%99s", usuario.nome);

                    printf("Digite a senha do cliente: ");
                    scanf("%19s", usuario.senha);

                    usuario.nivel = 2;

                    strcpy(usuario.estado_conta, "ativo");

                    printf("Digite o telefone do cliente: ");
                    scanf("%19s", usuario.tel);

                    printf("Digite o saldo do cliente: ");
                    if (scanf("%f", &usuario.saldo) != 1)
                    {
                        limpar_buffer();
                        break;
                    }

                    gerarIbanUnico(&ht, usuario.iban);
                    printf("IBAN gerado: %s\n", usuario.iban);

                    inserirUsuario(&ht, usuario);
                    printf("\nPrima ENTER para continuar...");
                    getchar();
                    getchar();
                    system("cls");
                    break;

                case 2:
                    listaUsuarios(&ht);
                    getchar();
                    getchar();
                    system("cls");
                    break;

                case 3:
                {
                    int opAtm;

                    do
                    {
                        printf("\n========== GESTAO DE ATMs ==========\n");
                        printf("1- Criar ATM\n");
                        printf("2- Adicionar Montante a ATM\n");
                        printf("3- Consultar Montante dos ATMs\n");
                        printf("0- Voltar\n");
                        printf("Opcao: ");
                        if (scanf("%d", &opAtm) != 1)
                        {
                            limpar_buffer();
                            opAtm = -1;
                        }

                        switch (opAtm)
                        {
                        case 1:
                            admin_criar_atm(atms, &qtd_atms);
                            break;
                        case 2:
                            admin_adicionar_montante_atm(atms, qtd_atms);
                            break;
                        case 3:
                            admin_consultar_atms(atms, qtd_atms);
                            break;
                        case 0:
                            printf("Voltando...\n");
                            break;
                        default:
                            printf("Opcao invalida!\n");
                        }

                        if (opAtm != 0)
                        {
                            printf("\nPrima ENTER para continuar...");
                            getchar();
                            getchar();
                            system("cls");
                        }

                    } while (opAtm != 0);

                    break;
                }

                case 4:
                    printf("Digite o nome do cliente que deseja encerrar a conta: ");
                    scanf("%99s", nome);

                    if (procurar_user(&ht, nome) > 0)
                    {
                        printf("Digite um dos IDs apresentados: ");
                        if (scanf("%d", &id) != 1)
                        {
                            limpar_buffer();
                            break;
                        }

                        encerrar_conta(&ht, id);
                    }
                    else
                    {
                        printf("Nenhum cliente encontrado com esse nome.\n");
                    }
                    printf("\nPrima ENTER para continuar...");
                    getchar();
                    getchar();
                    system("cls");
                    break;

                case 5:

                    printf("Digite o nome do cliente que deseja bloquear a conta: ");
                    scanf("%99s", nome);

                    if (procurar_user(&ht, nome) > 0)
                    {
                        printf("\nDigite um dos IDs apresentados: ");
                        if (scanf("%d", &id) != 1)
                        {
                            limpar_buffer();
                            break;
                        }

                        desativar_conta(&ht, id);
                    }
                    else
                    {
                        printf("Nenhum cliente encontrado com esse nome.\n");
                    }
                    printf("\nPrima ENTER para continuar...");
                    getchar();
                    getchar();
                    system("cls");
                    break;
                    
 				case 6:

                    printf("Digite o nome do cliente que deseja desbloquear a conta: ");
                    scanf("%99s", nome);

                    if (procurar_user(&ht, nome) > 0)
                    {
                        printf("\nDigite um dos IDs apresentados: ");
                        if (scanf("%d", &id) != 1)
                        {
                            limpar_buffer();
                            break;
                        }

                        desbloquear_conta(&ht, id);
                    }
                    else
                    {
                        printf("Nenhum cliente encontrado com esse nome.\n");
                    }
                    printf("\nPrima ENTER para continuar...");
                    getchar();
                    getchar();
                    system("cls");
                    break;
                case 7:
                {
                    system("cls");

                    int opRelatorio;
                    int origem, destino;
                    int top;

                    do
                    {
                        printf("\n========== RELATORIO DA REDE ==========\n");
                        printf("1 - Mostrar rede de transferencias\n");
                        printf("2 - Verificar caminho entre dois clientes\n");
                        printf("3 - Verificar ciclo de um cliente\n");
                        printf("4 - Ranking de volume enviado\n");
                        printf("0 - Voltar\n");
                        printf("Opcao: ");
                        if (scanf("%d", &opRelatorio) != 1)
                        {
                            limpar_buffer();
                            opRelatorio = -1;
                        }

                        switch (opRelatorio)
                        {
                        case 1:
                            grafo_imprimir_rede(&grafo);
                            break;

                        case 2:
                            printf("ID do cliente de origem: ");
                            if (scanf("%d", &origem) != 1)
                            {
                                limpar_buffer();
                                break;
                            }

                            if (buscar_usuario_por_id(&ht, origem) == NULL)
                            {
                                printf("O cliente de origem nao existe.\n");
                                break;
                            }

                            printf("ID do cliente de destino: ");
                            if (scanf("%d", &destino) != 1)
                            {
                                limpar_buffer();
                                break;
                            }

                            if (buscar_usuario_por_id(&ht, destino) == NULL)
                            {
                                printf("O cliente de destino nao existe.\n");
                                break;
                            }

                            if (grafo_existe_caminho(&grafo, origem, destino))
                                printf("\nExiste um caminho entre o cliente %d e o cliente %d.\n",
                                       origem, destino);
                            else
                                printf("\nNao existe caminho entre o cliente %d e o cliente %d.\n",
                                       origem, destino);

                            break;

                        case 3:
                            printf("ID do cliente: ");
                            if (scanf("%d", &origem) != 1)
                            {
                                limpar_buffer();
                                break;
                            }

                            if (buscar_usuario_por_id(&ht, origem) == NULL)
                            {
                                printf("O cliente nao existe.\n");
                                break;
                            }

                            if (grafo_tem_ciclo_a_partir(&grafo, origem))
                                printf("\nFoi detectado um ciclo de transferencias envolvendo o cliente %d.\n",
                                       origem);
                            else
                                printf("\nNao existe qualquer ciclo envolvendo o cliente %d.\n",
                                       origem);

                            break;

                        case 4:
                            printf("Quantos clientes deseja visualizar no ranking? ");
                            if (scanf("%d", &top) != 1)
                            {
                                limpar_buffer();
                                break;
                            }

                            if (top <= 0)
                            {
                                printf("Quantidade invalida.\n");
                                break;
                            }

                            grafo_ranking_volume(&grafo, top);
                            break;

                        case 0:
                            printf("A voltar ao menu do administrador...\n");
                            break;

                        default:
                            printf("Opcao invalida!\n");
                        }

                        if (opRelatorio != 0)
                        {
                            printf("\nPrima ENTER para continuar...");
                            getchar();
                            getchar();
                            system("cls");
                        }

                    } while (opRelatorio != 0);

                    break;
                }

                default:
                    printf("Opcao invalida!\n");
                }
            }
        }
        else if (acesso == 2)
        {
            opcao = -1;

            while (opcao != 6 && opcao != 0)
            {
                imprimeMenuUser();
                if (scanf("%d", &opcao) != 1)
                {
                    limpar_buffer();
                    opcao = -1;
                }
                printf("\n");

                switch (opcao)
                {
                case 0:
                    printf("Saindo do programa...\n");
                    break;
                case 6:
                    printf("Terminando sessao...\n");

                    idLogado = -1;

                    getchar();
                    getchar();
                    system("cls");
                    break;

                case 1:
                    break;

                case 2:
                    break;

                case 4:
                {
                    int opConsultar = -1;
                    Lista_Cliente *Cliente = consultar(&ht, idLogado);

                    do
                    {
                        imprimeConsultar();
                        if (scanf("%d", &opConsultar) != 1)
                        {
                            limpar_buffer();
                            opConsultar = -1;
                        }

                        switch (opConsultar)
                        {
                        case 1:
                            if (Cliente)
                                printf("\nSaldo: %.2f Kz\n", Cliente->usuario.saldo);
                            else
                                printf("\nErro ao consultar saldo.\n");
                            break;
                        case 2:
                            if (Cliente)
                                printf("\nIBAN: %s\n", Cliente->usuario.iban);
                            else
                                printf("\nErro ao consultar IBAN.\n");
                            break;
                        case 3:
                            grafo_historico_cliente(&grafo, idLogado);
                            break;
                        case 4:
                            cliente_listar_atms_com_dinheiro(atms, qtd_atms);
                            break;
                        case 0:
                            printf("Voltando...\n");
                            break;
                        default:
                            printf("Opcao invalida!\n");
                        }

                        if (opConsultar != 0)
                        {
                            printf("\nPrima ENTER para continuar...");
                            getchar();
                            getchar();
                            system("cls");
                        }

                    } while (opConsultar != 0);

                    break;
                }

                case 3:
                {
                    char iban[22];
                    float valor;
                    int i, valido;

                    printf("\n========== TRANSFERENCIA ==========\n");

                    printf("Digite as Coordenadas Bancarias (IBAN) do destinatario: ");
                    if (scanf("%21s", iban) != 1)
                    {
                        limpar_buffer();
                        break;
                    }

                    valido = 1;
                    for (i = 0; iban[i] != '\0'; i++)
                    {
                        if (iban[i] < '0' || iban[i] > '9')
                        {
                            valido = 0;
                            break;
                        }
                    }

                    if (!valido)
                    {
                        printf("\nIBAN invalido â€” apenas numeros sao permitidos.\n");
                        printf("\nPrima ENTER para continuar...");
                        limpar_buffer();
                        getchar();
                        system("cls");
                        break;
                    }

                    Lista_Cliente *destino = buscar_usuario_por_iban(&ht, iban);

                    if (destino == NULL)
                    {
                        printf("\nIBAN nao encontrado.\n");
                        printf("\nPrima ENTER para continuar...");
                        limpar_buffer();
                        getchar();
                        system("cls");
                        break;
                    }

                    printf("\nDestinatario encontrado: ID %d - %s\n", destino->usuario.id, destino->usuario.nome);

                    printf("Digite o valor da transferencia: ");
                    if (scanf("%f", &valor) != 1)
                    {
                        limpar_buffer();
                        break;
                    }

                    transferir(&ht, &grafo, idLogado, destino->usuario.id, valor);

                    printf("\nPrima ENTER para continuar...");
                    getchar();
                    getchar();
                    system("cls");
                    break;
                }
                default:
                    printf("Opcao invalida!\n");
                }
            }
        }
        else
        {
            printf("Login invalido\n");
            printf("\nPrima ENTER para continuar...");
            getchar();
            getchar();
            system("cls");
        }
    } while (opcao != 0);

    grafo_destruir(&grafo);
    return 0;
}
