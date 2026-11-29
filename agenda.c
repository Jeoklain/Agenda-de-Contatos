#include <stdio.h>
#include <string.h>
#define MAX 100

// Funcoes
// ---- visual (ANSI) ----
// limpa a tela e leva o cursor ao canto de cima
void limparTela(void) {
	printf("\033[2J\033[H");
}

// espera o usuario apertar Enter antes de voltar ao menu
void pausar(void) {
	char c;
	printf("\nPressione Enter para voltar ao menu...");
	// descarta o que sobrou da ultima leitura, ate o Enter
	do {
		scanf("%c", &c);
	} while (c != '\n');
	// espera um Enter novo
	do {
		scanf("%c", &c);
	} while (c != '\n');
}

// ---- agenda ----
// copia um texto para outro letra por letra (texto nao se copia com =)
void copiar(char destino[], char origem[]) {
	// variaveis
	int i;

	// processamento
	for (i = 0; origem[i] != '\0'; i++) {
		destino[i] = origem[i];
	}
	destino[i] = '\0';
}

// cadastra um contato no fim da lista e devolve o novo total
int cadastrar(char Nomes[][50], char Telefones[][20], int total) {
	printf("Cadastrar Contato \n");

	// processamento: so cadastra se ainda houver espaco
	if (total >= MAX) {
		printf("Agenda cheia \n");
	} else {
		// entrada
		printf("Nome: ");
		scanf(" %49[^\n]", Nomes[total]);
		printf("Telefone: ");
		scanf(" %19[^\n]", Telefones[total]);
		total++;
		printf("Contato cadastrado! \n");
	}
	return total;
}

// mostra todos os contatos com o nome exato digitado
void consultar(char Nomes[][50], char Telefones[][20], int total) {
	// variaveis
	char nome[50];
	int encontrado = 0;

	// entrada
	printf("Nome do contato para consultar: ");
	scanf(" %49[^\n]", nome);

	// processamento e saida: mostra todos com o mesmo nome
	for (int i = 0; i < total; i++) {
		if (strcmp(Nomes[i], nome) == 0) {
			printf("Nome: %s, Telefone: %s \n", Nomes[i], Telefones[i]);
			encontrado = 1;
		}
	}

	if (encontrado == 0) {
		printf("Contato nao encontrado \n");
	}
}

// mostra todos os contatos na ordem em que foram cadastrados
void listar(char Nomes[][50], char Telefones[][20], int total) {
	// variaveis
	int i;

	// saida
	printf("Listar Contatos \n");
	if (total == 0) {
		printf("Agenda vazia \n");
	} else {
		for (i = 0; i < total; i++) {
			printf("Nome: %s, Telefone: %s \n", Nomes[i], Telefones[i]);
		}
	}
}

// exclui o contato e puxa os seguintes uma posicao para tras; devolve o novo total
int excluir(char Nomes[][50], char Telefones[][20], int total) {
	// variaveis
	char nome[50];
	int encontrado = 0;

	// entrada
	printf("Nome do contato para excluir: ");
	scanf(" %49[^\n]", nome);

	// processamento
	for (int i = 0; i < total; i++) {
		if (strcmp(Nomes[i], nome) == 0) {
			for (int j = i; j < total - 1; j++) {
				copiar(Nomes[j], Nomes[j + 1]);
				copiar(Telefones[j], Telefones[j + 1]);
			}
			total--;
			encontrado = 1;
			break;
		}
	}

	// saida
	if (encontrado == 0) {
		printf("Contato nao encontrado \n");
	} else {
		printf("Contato excluido! \n");
	}

	return total;
}

// troca o nome e o telefone de um contato
void alterar(char Nomes[][50], char Telefones[][20], int total) {
	// variaveis
	char nome[50];
	int encontrado = 0;

	// entrada
	printf("Nome do contato para alterar: ");
	scanf(" %49[^\n]", nome);

	// processamento: le os dados novos por cima, na mesma posicao
	for (int i = 0; i < total; i++) {
		if (strcmp(Nomes[i], nome) == 0) {
			printf("Novo nome: ");
			scanf(" %49[^\n]", Nomes[i]);
			printf("Novo telefone: ");
			scanf(" %19[^\n]", Telefones[i]);
			encontrado = 1;
			break;
		}
	}

	// saida
	if (encontrado == 0) {
		printf("Contato nao encontrado \n");
	} else {
		printf("Contato alterado! \n");
	}
}

// mostra os contatos que tem um pedaco do nome digitado
void pesquisar(char Nomes[][50], char Telefones[][20], int total) {
	// variaveis
	char parte[50];
	int encontrado = 0;

	// entrada
	printf("Parte do nome para pesquisar: ");
	scanf(" %49[^\n]", parte);

	// processamento e saida: strstr procura o pedaco dentro do nome
	for (int i = 0; i < total; i++) {
		if (strstr(Nomes[i], parte) != NULL) {
			printf("Nome: %s, Telefone: %s \n", Nomes[i], Telefones[i]);
			encontrado = 1;
		}
	}

	if (encontrado == 0) {
		printf("Contato nao encontrado \n");
	}
}

int main(void) {
	// variaveis
	char Nomes[MAX][50];
	char Telefones[MAX][20];
	int total = 0;
	int opcao;

	// menu: repete ate escolher a opcao 7
	do {
		limparTela();
		printf("\033[1;36m");   // liga negrito e cor ciano
		printf("+==============================+\n");
		printf("|      AGENDA DE CONTATOS      |\n");
		printf("+==============================+\n");
		printf("\033[0m");      // volta ao normal
		printf("|  1. Cadastrar Contato        |\n");
		printf("|  2. Consultar Contato        |\n");
		printf("|  3. Listar Contatos          |\n");
		printf("|  4. Excluir Contato          |\n");
		printf("|  5. Alterar Contato          |\n");
		printf("|  6. Pesquisa Parcial         |\n");
		printf("|  7. Sair                     |\n");
		printf("+------------------------------+\n");
		// entrada
		printf("Escolha uma opcao: ");
		opcao = 0;   // se digitar letra, cai no default
		scanf("%i", &opcao);
		limparTela();

		// processamento: chama a funcao da opcao escolhida
		switch (opcao) {
			case 1:
				total = cadastrar(Nomes, Telefones, total);
				break;
			case 2:
				consultar(Nomes, Telefones, total);
				break;
			case 3:
				listar(Nomes, Telefones, total);
				break;
			case 4:
				total = excluir(Nomes, Telefones, total);
				break;
			case 5:
				alterar(Nomes, Telefones, total);
				break;
			case 6:
				pesquisar(Nomes, Telefones, total);
				break;
			case 7:
				printf("Saindo.... \n");
				break;
			default:
				printf("Opcao Invalida! \n");
		}
		if (opcao != 7) {
			pausar();
		}
	} while (opcao != 7);
	return 0;
}
