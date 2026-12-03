#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "estoque.h"
#include "receita.h"
#include "cliente_pedido.h"
#include "serializacao.h"

#define MAX_RECEITAS 512
#define MAX_INGREDIENTES 512
void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}
void registrar_pedido(struct pedido **p, struct cliente **c, receita_t *R, int qtd_receitas) {
    if (qtd_receitas == 0) {
        printf(">> Erro: Cadastre pelo menos uma receita (Opcao 1) antes de registrar um pedido.\n");
        return;
    }

    int cod_pedido;
    printf("Digite o codigo do pedido: ");
    scanf("%d", &cod_pedido);
    limparBuffer();

    for (int i = 0; i < d; i++) {
        if ((*p)[i].codigo == cod_pedido) {
            printf(">> Erro: Ja existe um pedido com o codigo %d!\n", cod_pedido);
            return;
        }
    }

    struct pedido *temp_p = realloc(*p, (d + 1) * sizeof(struct pedido));
    if (temp_p == NULL) {
        printf(">> Erro de memoria ao criar pedido!\n");
        return;
    }
    *p = temp_p;

    (*p)[d].codigo = cod_pedido;
    (*p)[d].valor = 0.0f;

    printf("Digite a data do pedido (dd/mm/aaaa): ");
    fgets((*p)[d].data, sizeof((*p)[d].data), stdin);
    if (strchr((*p)[d].data, '\n') == NULL) {
        limparBuffer();
    } else {
        (*p)[d].data[strcspn((*p)[d].data, "\n")] = '\0';
    }

    unsigned cod_cliente;
    printf("Digite o codigo do cliente: ");
    scanf("%u", &cod_cliente);
    limparBuffer();

    int idx_cliente = -1;
    for (int i = 0; i < k; i++) {
        if ((*c)[i].codigo == cod_cliente) {
            idx_cliente = i;
            break;
        }
    }

    if (idx_cliente != -1) {
        (*p)[d].c = (*c)[idx_cliente];
        printf(">> Cliente encontrado: %s\n", (*c)[idx_cliente].nome);
    } else {
        printf(">> Cliente nao cadastrado. Informe os dados para cadastro rapido:\n");
        struct cliente *temp_c = realloc(*c, (k + 1) * sizeof(struct cliente));
        if (temp_c == NULL) {
            printf(">> Erro de memoria ao cadastrar cliente!\n");
            return;
        }
        *c = temp_c;

        (*c)[k].codigo = cod_cliente;
        printf("Nome do cliente: ");
        fgets((*c)[k].nome, sizeof((*c)[k].nome), stdin);
        (*c)[k].nome[strcspn((*c)[k].nome, "\n")] = '\0';

        printf("Endereco do cliente: ");
        fgets((*c)[k].endereço, sizeof((*c)[k].endereço), stdin);
        (*c)[k].endereço[strcspn((*c)[k].endereço, "\n")] = '\0';

        printf("Telefone do cliente: ");
        scanf("%d", &(*c)[k].telefone);
        limparBuffer();

        (*p)[d].c = (*c)[k];
        k++;
    }

    int quant_r;
    printf("Digite a quantidade de receitas diferentes no pedido: ");
    scanf("%d", &quant_r);
    limparBuffer();

    if (quant_r <= 0) {
        printf(">> Quantidade invalida!\n");
        return;
    }

   
    (*p)[d].receita = malloc(quant_r * sizeof(int));
    (*p)[d].quantidade = malloc(quant_r * sizeof(int));

    for (int i = 0; i < quant_r; i++) {
        int cod_rec, qtd_item, achou_rec = 0;
        do {
            printf("Codigo da receita #%d: ", i + 1);
            scanf("%d", &cod_rec);
            limparBuffer();

            for (int j = 0; j < qtd_receitas; j++) {
                if (R[j].codigo == (unsigned)cod_rec) {
                    achou_rec = 1;
                    printf("Quantidade de '%s': ", R[j].nome);
                    scanf("%d", &qtd_item);
                    limparBuffer();

                    (*p)[d].receita[i] = cod_rec;
                    (*p)[d].quantidade[i] = qtd_item;
                    (*p)[d].valor += qtd_item * R[j].preco;
                    break;
                }
            }
            if (!achou_rec) {
                printf(">> Codigo de receita inexistente! Tente novamente.\n");
            }
        } while (!achou_rec);
    }

    printf("Digite o status inicial do pedido (ex: Ativo, Preparando): ");
    fgets((*p)[d].status, sizeof((*p)[d].status), stdin);
    (*p)[d].status[strcspn((*p)[d].status, "\n")] = '\0';

    printf(">> Pedido #%d registrado com sucesso! Valor total: R$ %.2f\n", (*p)[d].codigo, (*p)[d].valor);
    d++;
}



void cadastrar_cliente(struct cliente **c) {
    unsigned codigo;
    char nome[50];
    char endereco[50];
    int telefone;

    printf("Digite o codigo do cliente: ");
    scanf("%u", &codigo);
    limparBuffer();

    for (int i = 0; i < k; i++) {
        if ((*c)[i].codigo == codigo) {
            printf(">> Erro: Ja existe um cliente com o codigo %u!\n", codigo);
            return;
        }
    }

    printf("Digite o nome do cliente: ");
    fgets(nome, sizeof(nome), stdin);
    nome[strcspn(nome, "\n")] = '\0';

    printf("Digite o endereco do cliente: ");
    fgets(endereco, sizeof(endereco), stdin);
    endereco[strcspn(endereco, "\n")] = '\0';

    printf("Digite o telefone do cliente: ");
    scanf("%d", &telefone);
    limparBuffer();

    struct cliente *temp = realloc(*c, (k + 1) * sizeof(struct cliente));
    if (temp == NULL) {
        printf(">> Erro de memoria ao cadastrar cliente!\n");
        return;
    }
    *c = temp;

    (*c)[k].codigo = codigo;
    strcpy((*c)[k].nome, nome);
    strcpy((*c)[k].endereço, endereco);
    (*c)[k].telefone = telefone;
    k++;

    printf(">> Cliente cadastrado com sucesso!\n");
}

void exibirStatusEstoque(int status) {
    switch (status) {
        case SUCESSO: printf(" Operacao realizada com sucesso!\n"); break;
        case CODIGO_EXISTENTE: printf(" Erro: Ja existe um ingrediente com esse codigo.\n"); break;
        case CODIGO_INEXISTENTE: printf(" Erro: Codigo nao encontrado.\n"); break;
        case INGREDIENTE_EXISTENTE: printf(" Erro: Ingrediente ja cadastrado.\n"); break;
        case INGREDIENTE_INEXISTENTE: printf(" Erro: Ingrediente inexistente.\n"); break;
        case ESTOQUE_POUCO: printf(" Erro: Quantidade insuficiente no estoque.\n"); break;
        case UNIDADE_INVALIDA: printf(" Erro: Unidade de medida invalida.\n"); break;
        case SEM_MEMORIA: printf(" Erro: Memoria insuficiente.\n"); break;
        case ESTOQUE_NAO_INICIADO: printf(" Erro: Estoque nao iniciado.\n"); break;
        default: printf(" Erro na operacao (Codigo: %d).\n", status); break;
    }
}

void telaCadastrarIngrediente() {
    char nome[64];
    unsigned codigo;
    int unidade;
    float qtd_min, custo;

    printf("\n CADASTRAR INGREDIENTE \n");
    printf("Codigo numerico: ");
    scanf("%u", &codigo);
    limparBuffer();

    printf("Nome: ");
    fgets(nome, sizeof(nome), stdin);
    nome[strcspn(nome, "\n")] = '\0';

    printf("Unidade (0-Kg, 1-Litros, 2-mL, 3-Unidade): ");
    scanf("%d", &unidade);
    limparBuffer();

    printf("Quantidade minima no estoque: ");
    scanf("%f", &qtd_min);
    limparBuffer();

    printf("Custo unitario (R$): ");
    scanf("%f", &custo);
    limparBuffer();

    int res = ingrediente_adicionar(nome, codigo, unidade, qtd_min, custo);
    exibirStatusEstoque(res);
}

void telaConsultarEstoque() {
    unsigned codigo;
    printf("\nDigite o codigo do ingrediente: ");
    scanf("%u", &codigo);
    limparBuffer();

    ingrediente_t *ing = ingrediente_checar(codigo);

    if (ing == NULL) {
        printf(" Erro: Ingrediente/Codigo inexistente!\n");
        return;
    }

    const char *unidades[] = {"Kg", "L", "mL", "Un"};
    const char *un = (ing->unidade_de_medida >= 0 && ing->unidade_de_medida <= 3)
        ? unidades[ing->unidade_de_medida] : "?";

    printf("Cod: %u | %s | Qtd: %.2f %s (Min: %.2f) | Custo: R$ %.2f\n",
           ing->codigo,
           ing->nome,
           ing->quantidade,
           un,
           ing->quatidade_minima,
           ing->custo_unitario);
}

void telaMovimentarEstoque() {
    int acao;
    unsigned codigo, quantidade;
    printf("\n MOVIMENTAR ESTOQUE \n");
    printf("1. Adicionar quantidade ao estoque\n");
    printf("2. Remover quantidade do estoque\n");
    printf("Escolha: ");
    scanf("%d", &acao);
    limparBuffer();

    printf("Codigo do ingrediente: ");
    scanf("%u", &codigo);
    limparBuffer();

    printf("Quantidade: ");
    scanf("%u", &quantidade);
    limparBuffer();

    int res;
    if (acao == 1) {
        res = estoque_adicionar(codigo, quantidade);
        exibirStatusEstoque(res);
    } else if (acao == 2) {
        res = estoque_remover(codigo, quantidade);
        exibirStatusEstoque(res);
    } else {
        printf("Opcao invalida!\n");
    }
}

int main() {
    int opcao;
    estoque_iniciar(NULL);
    receita_iniciar(NULL, 0);
    struct cliente *lista_clientes = NULL;
    struct pedido *lista_pedidos = NULL;
    receita_t lista_receitas[MAX_RECEITAS];
    int qtd_receitas = 0;

    do {
        printf("\nMENU DE OPCOES\n");
        printf("1. Cadastrar receita\n");
        printf("2. Listar receitas\n");
        printf("3. Buscar, alterar ou remover receitas\n");
        printf("4. Cadastrar ingrediente\n");
        printf("5. Consultar estoque\n");
        printf("6. Adicionar ou remover ingredientes do estoque\n");
        printf("7. Cadastrar cliente\n");
        printf("8. Listar, buscar ou alterar clientes\n");
        printf("9. Remover cliente\n");
        printf("10. Registrar pedido\n");
        printf("11. Consultar pedidos\n");
        printf("12. Atualizar ou cancelar pedido\n");
        printf("13. Gerar relatorio\n");
        printf("14. Salvar pedidos em arquivo. (formato .bin)");
        printf("15. Salvar pedidos em arquivo. (formato .csv)");
        printf("16. Salvar clientes em arquivo. (formato .bin)");
        printf("17. Salvar clientes em arquivo. (formato .csv)");
        printf("0. Sair\n");
        printf("Escolha uma opcao: ");
        
        if (scanf("%d", &opcao) != 1) {
            printf("Entrada invalida! Digite apenas numeros.\n");
            limparBuffer();
            continue;
        }
        limparBuffer();

        switch (opcao) {
            case 1: {
                char nome[128];
                unsigned codigo, ing_codigo, ing_qtd;
                int categoria, add_mais;
                float preco;

                printf("Codigo da receita: ");
                scanf("%u", &codigo);
                limparBuffer();

                printf("Nome da receita: ");
                fgets(nome, sizeof(nome), stdin);
                nome[strcspn(nome, "\n")] = '\0';

                printf("Categoria (0-Massa, 1-Salada, 2-Sobremesa, 3-Bebidas, 4-Salgado, 5-Carne, 6-Frango): ");
                scanf("%d", &categoria);
                limparBuffer();

                printf("Preco: ");
                scanf("%f", &preco);
                limparBuffer();

                int status = receita_adicionar(nome, codigo, categoria, preco);
                if (status != SUCESSO) {
                    printf("Erro ao cadastrar receita (codigo %d).\n", status);
                    break;
                }

                do {
                    printf("Codigo do ingrediente: ");
                    scanf("%u", &ing_codigo);
                    limparBuffer();

                    printf("Quantidade necessaria: ");
                    scanf("%u", &ing_qtd);
                    limparBuffer();

                    status = receita_adicionar_ingrediente(codigo, ing_codigo, ing_qtd);
                    if (status != SUCESSO) {
                        printf("Erro ao adicionar ingrediente (codigo %d).\n", status);
                    }

                    printf("Adicionar outro ingrediente? (1-Sim / 0-Nao): ");
                    scanf("%d", &add_mais);
                    limparBuffer();
                } while (add_mais == 1);

                printf("Receita cadastrada!\n");
                break;
            }

            case 2: {
                receita_t lista[MAX_RECEITAS];
                int total = receita_listar(lista, MAX_RECEITAS, NOME, CRESCENTE);

                if (total < 0) {
                    printf("Erro ao listar receitas.\n");
                    break;
                }

                for (int i = 0; i < total; i++) {
                    printf("[%u] %s - R$ %.2f (Cat: %d)\n",
                        lista[i].codigo, lista[i].nome, lista[i].preco, lista[i].categoria);
                }
                break;
            }

            case 3: {
                int sub;
                printf("\n1. Buscar por nome\n2. Editar receita\n3. Remover receita\nOpcao: ");
                scanf("%d", &sub);
                limparBuffer();

                if (sub == 1) {
                    char termo[128];
                    receita_t resultados[MAX_RECEITAS];
                    printf("Nome para buscar: ");
                    fgets(termo, sizeof(termo), stdin);
                    termo[strcspn(termo, "\n")] = '\0';

                    int encontrados = receita_procurar(NOME, resultados, termo);
                    for (int i = 0; i < encontrados; i++) {
                        printf("[%u] %s - R$ %.2f\n", resultados[i].codigo, resultados[i].nome, resultados[i].preco);
                    }
                } 
                else if (sub == 2) {
                    unsigned codigo;
                    char novo_nome[128];
                    float novo_preco;
                    int nova_cat;

                    printf("Codigo da receita a editar: ");
                    scanf("%u", &codigo);
                    limparBuffer();

                    printf("Novo nome: ");
                    fgets(novo_nome, sizeof(novo_nome), stdin);
                    novo_nome[strcspn(novo_nome, "\n")] = '\0';

                    printf("Novo preco: ");
                    scanf("%f", &novo_preco);
                    limparBuffer();

                    printf("Nova categoria: ");
                    scanf("%d", &nova_cat);
                    limparBuffer();

                    receita_editar(NOME, codigo, novo_nome);
                    receita_editar(PRECO, codigo, novo_preco);
                    receita_editar(CATEGORIA, codigo, nova_cat);
                } 
                else if (sub == 3) {
                    unsigned codigo;
                    printf("Codigo da receita a remover: ");
                    scanf("%u", &codigo);
                    limparBuffer();
                    receita_remover(codigo);
                }
                break;
            }

            case 4:
                printf("\n Voce escolheu Cadastrar ingrediente \n");
                telaCadastrarIngrediente();
                break;

            case 5:
                printf("\n Voce escolheu Consultar estoque...\n");
                telaConsultarEstoque();
                break;
                
            case 6:
                printf("\n Voce escolheu adicionar ou remover ingredientes do estoque\n");
                telaMovimentarEstoque();
                break;

            case 7:
                cadastrar_cliente(&lista_clientes);
                break;

            case 8: { 
                int sub;
                char nome_busca[50];
                int codigo_busca;
                printf("\n1. Listar por codigo\n2. Listar por nome\n3. Buscar por nome\n4. Alterar cliente\nEscolha: ");
                scanf("%d", &sub);
                limparBuffer();
                if (sub == 1) {
                    if (k == 0) {
                        printf("Nenhum cliente cadastrado.\n");
                    } else {
                        struct cliente *aux_c = calloc(k, sizeof(struct cliente));
                        ordenar_cliente_por_codigo(lista_clientes, aux_c, &k);
                        for (int i = 0; i < k; i++) {
                            printf("Cod: %u | Nome: %s | Endereco: %s | Tel: %d\n",
                                lista_clientes[i].codigo, lista_clientes[i].nome,
                                lista_clientes[i].endereço, lista_clientes[i].telefone);
                        }
                        free(aux_c);
                    }
                } 
                else if (sub == 2) {
                    if (k == 0) {
                        printf("Nenhum cliente cadastrado.\n");
                    } else {
                        struct cliente *aux_c = calloc(k, sizeof(struct cliente));
                        ordenar_cliente_por_nome(lista_clientes, aux_c, &k);
                        for (int i = 0; i < k; i++) {
                            printf("Cod: %u | Nome: %s | Endereco: %s | Tel: %d\n",
                                lista_clientes[i].codigo, lista_clientes[i].nome,
                                lista_clientes[i].endereço, lista_clientes[i].telefone);
                        }
                        free(aux_c);
                    }
                }

                 
                 
                else if (sub == 3) {
                    if (k == 0) {
                        printf("Nenhum cliente cadastrado.\n");
                    } else {
                        printf("Digite o nome para buscar: ");
                        fgets(nome_busca, sizeof(nome_busca), stdin);
                        nome_busca[strcspn(nome_busca, "\n")] = '\0';

                        int achou = 0;
                        for (int i = 0; i < k; i++) {
                            if (strstr(lista_clientes[i].nome, nome_busca) != NULL) {
                                printf("Cod: %u | Nome: %s | Endereco: %s | Tel: %d\n",
                                        lista_clientes[i].codigo, lista_clientes[i].nome,
                                        lista_clientes[i].endereço, lista_clientes[i].telefone);
                                    achou = 1;
                            }
                        }
                        if (!achou) {
                            printf(">> Nenhum cliente encontrado com o nome \"%s\".\n", nome_busca);
                        }
                    }
                } 
                else if (sub == 4) {
                    printf("Digite o codigo do cliente a alterar: ");
                    scanf("%d", &codigo_busca);
                    limparBuffer();

                    int achou = 0;
                    for (int i = 0; i < k; i++) {
                        if (lista_clientes[i].codigo == (unsigned)codigo_busca) {
                            achou = 1;
                            printf("Novo nome: ");
                            fgets(lista_clientes[i].nome, sizeof(lista_clientes[i].nome), stdin);
                            lista_clientes[i].nome[strcspn(lista_clientes[i].nome, "\n")] = '\0';

                            printf("Novo endereco: ");
                            fgets(lista_clientes[i].endereço, sizeof(lista_clientes[i].endereço), stdin);
                            lista_clientes[i].endereço[strcspn(lista_clientes[i].endereço, "\n")] = '\0';

                            printf("Novo telefone: ");
                            scanf("%d", &lista_clientes[i].telefone);
                            limparBuffer();

           
                            for (int j = 0; j < d; j++) {
                                if (lista_pedidos[j].c.codigo == (unsigned)codigo_busca) {
                                    lista_pedidos[j].c = lista_clientes[i];
                                }
                            }
                            printf(">> Cliente alterado com sucesso!\n");
                            break;
                        }
                    }
                    if (!achou) {
                        printf(">> Erro: Cliente com codigo %d nao encontrado.\n", codigo_busca);
                    }
                }
                break;
            }

            case 9: {
                int codigo_busca;
                printf("Digite o codigo do cliente a remover: ");
                scanf("%d", &codigo_busca);
                limparBuffer();

                int achou = 0;
                for (int i = 0; i < k; i++) {
                    if (lista_clientes[i].codigo == (unsigned)codigo_busca) {
                        achou = 1;
                        for (int j = i; j < k - 1; j++) {
                            lista_clientes[j] = lista_clientes[j + 1];
                        }
                        k--;
                        if (k == 0) {
                            free(lista_clientes);
                            lista_clientes = NULL;
                        } else {
                            struct cliente *temp = realloc(lista_clientes, k * sizeof(struct cliente));
                            if (temp != NULL) lista_clientes = temp;
                        }
                        printf(">> Cliente removido com sucesso!\n");
                        break;
                    }
                }
                if (!achou) {
                    printf(">> Erro: Cliente com codigo %d nao encontrado.\n", codigo_busca);
                }
                break;
            }

            case 10: {
                qtd_receitas = receita_listar(lista_receitas, MAX_RECEITAS, NOME, CRESCENTE);
                if (qtd_receitas < 0) qtd_receitas = 0;
                    registrar_pedido(&lista_pedidos, &lista_clientes, lista_receitas, qtd_receitas);
                break;
            }

            case 11: {
                if (d == 0) {
                    printf("Nenhum pedido cadastrado.\n");
                    break;
                }

                int sub, codigo_busca, leu;
                char nome_busca[50], data_busca[16];

                printf("\n1. Buscar por codigo\n2. Buscar por cliente e data\n3. Listar por codigo\n4. Listar por preco\nEscolha: ");
                scanf("%d", &sub);
                limparBuffer();

                if (sub == 1) {
                    do {
                        printf("Codigo do pedido: ");
                        leu = scanf("%d", &codigo_busca);
                        limparBuffer();

                        if (leu != 1 || codigo_busca < 0) {
                            printf("O valor digitado nao e inteiro ou e negativo, tente novamente.\n");
                        }
                    } while (leu != 1 || codigo_busca < 0);

                    int achou = 0;
                    for (int i = 0; i < d; i++) {
                        if (lista_pedidos[i].codigo == codigo_busca) {
                            printf("Pedido #%d | Cliente: %s (Cod: %u) | Data: %s | Status: %s | Valor: R$ %.2f\n",
                                   lista_pedidos[i].codigo,
                                   lista_pedidos[i].c.nome,
                                   lista_pedidos[i].c.codigo,
                                   lista_pedidos[i].data,
                                   lista_pedidos[i].status,
                                   lista_pedidos[i].valor);
                            achou = 1;
                            break;
                        }
                    }
                    if (!achou) {
                        printf(">> Pedido #%d nao encontrado.\n", codigo_busca);
                    }
                } 
                else if (sub == 2) {
                    printf("Nome do cliente: ");
                    fgets(nome_busca, sizeof(nome_busca), stdin);
                    nome_busca[strcspn(nome_busca, "\n")] = '\0';

                    printf("Data (dd/mm/aaaa): ");
                    fgets(data_busca, sizeof(data_busca), stdin);
                    if (strchr(data_busca, '\n') == NULL) {
                        limparBuffer();
                    } else {
                        data_busca[strcspn(data_busca, "\n")] = '\0';
                    }

                    int achou = 0;
                    for (int i = 0; i < d; i++) {
                        if (strstr(lista_pedidos[i].c.nome, nome_busca) != NULL &&
                            strcmp(lista_pedidos[i].data, data_busca) == 0) {
                            printf("Pedido #%d | Cliente: %s | Data: %s | Status: %s | Valor: R$ %.2f\n",
                                   lista_pedidos[i].codigo,
                                   lista_pedidos[i].c.nome,
                                   lista_pedidos[i].data,
                                   lista_pedidos[i].status,
                                   lista_pedidos[i].valor);
                            achou = 1;
                        }
                    }
                    if (!achou) {
                        printf(">> Nenhum pedido encontrado para \"%s\" na data %s.\n", nome_busca, data_busca);
                    }
                } 
                else if (sub == 3) {
                    struct pedido *aux_p = calloc(d, sizeof(struct pedido));
                    ordenar_pedido_por_codigo(lista_pedidos, aux_p, &d);
                    for (int i = 0; i < d; i++) {
                        printf("Pedido #%d | Cliente: %s | Data: %s | Status: %s | Valor: R$ %.2f\n",
                               lista_pedidos[i].codigo,
                               lista_pedidos[i].c.nome,
                               lista_pedidos[i].data,
                               lista_pedidos[i].status,
                               lista_pedidos[i].valor);
                    }
                    free(aux_p);
                } 
                else if (sub == 4) {
                    struct pedido *aux_p = calloc(d, sizeof(struct pedido));
                    ordenar_pedido_por_preço(lista_pedidos, aux_p, &d);
                    for (int i = 0; i < d; i++) {
                        printf("Pedido #%d | Cliente: %s | Data: %s | Status: %s | Valor: R$ %.2f\n",
                               lista_pedidos[i].codigo,
                               lista_pedidos[i].c.nome,
                               lista_pedidos[i].data,
                               lista_pedidos[i].status,
                               lista_pedidos[i].valor);
                    }
                    free(aux_p);
                }
                break;
            }

            case 12: {
                if (d == 0) {
                    printf("Nenhum pedido cadastrado.\n");
                    break;
                }

                int codigo_pedido;
                printf("Codigo do pedido: ");
                scanf("%d", &codigo_pedido);
                limparBuffer();

                int achou = 0;
                for (int i = 0; i < d; i++) {
                    if (lista_pedidos[i].codigo == codigo_pedido) {
                        achou = 1;
                        printf("Status atual do pedido #%d: %s\n", codigo_pedido, lista_pedidos[i].status);
                        printf("Novo status (ex: Preparando, Entregue, Cancelado): ");
                        fgets(lista_pedidos[i].status, sizeof(lista_pedidos[i].status), stdin);
                        if (strchr(lista_pedidos[i].status, '\n') == NULL) {
                            limparBuffer();
                        } else {
                            lista_pedidos[i].status[strcspn(lista_pedidos[i].status, "\n")] = '\0';
                        }
                        printf(">> Status do pedido #%d atualizado para: %s\n", codigo_pedido, lista_pedidos[i].status);
                        break;
                    }
                }
                if (!achou) {
                    printf(">> Erro: Pedido #%d nao encontrado.\n", codigo_pedido);
                }
                break;
            }

            case 13: {
                qtd_receitas = receita_listar(lista_receitas, MAX_RECEITAS, NOME, CRESCENTE);
                if (qtd_receitas < 0) qtd_receitas = 0;
                float faturamento_total = 0.0;

                printf("\n RELATORIO GERAL DO SISTEMA \n");
                printf("Total de clientes cadastrados: %d\n", k);
                printf("Total de receitas cadastradas: %d\n", qtd_receitas);
                printf("Total de pedidos registrados: %d\n", d);

                for (int i = 0; i < d; i++) {
                    faturamento_total += lista_pedidos[i].valor;
                }
                printf("Faturamento total dos pedidos: R$ %.2f\n", faturamento_total);

                if (d > 0) {
                    printf("\n--- Resumo dos Pedidos ---\n");
                    for (int i = 0; i < d; i++) {
                        printf("Pedido #%d | Cliente: %s | Data: %s | Status: %s | Valor: R$ %.2f\n",
                            lista_pedidos[i].codigo,
                            lista_pedidos[i].c.nome,
                            lista_pedidos[i].data,
                            lista_pedidos[i].status,
                            lista_pedidos[i].valor);
                    }
                }
                printf("==================================\n");
                break;
            }

            case 14:
                salvarClientes(BIN, lista_clientes);
                break;
            case 15:
                salvarClientes(CSV, lista_clientes);
                break;
            case 16:
                salvarPedidos(BIN, lista_pedidos)
                break;
            case 17:
                salvarPedidos(CSV, lista_pedidos)
                break;                                


            case 0:
                printf("\nSaindo do programa...\n");
                break;

            default:
                printf("\nOpcao invalida! Tente novamente.\n");
                break;
        }


    } while (opcao != 0);

    receita_encerrar(); 
    estoque_encerrar();
    for (int i = 0; i < d; i++) {
        free(lista_pedidos[i].receita);
        free(lista_pedidos[i].quantidade);
    }
    free(lista_pedidos);
    free(lista_clientes);

    return 0;
}
