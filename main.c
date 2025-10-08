#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NOME_ARQUIVO "database_alunos.txt"
/*
	c.dado é o dado de uma struct
	p->dado é o dado de um ponteiro de struct
*/
typedef struct tipo_aluno {
	int matricula;
	char nome[100];
	char curso[100];
	struct tipo_aluno *prox;
} Aluno;

void iniciar(Aluno **cabeca){
	*cabeca = NULL;
}

void insere(char nome[100], char curso[100], int matricula, Aluno **cabeca){
	Aluno *novo;
	novo = (Aluno *) malloc(sizeof(Aluno));
	if (novo == NULL) {
		printf("Erro: Falha na alocacao de memoria para novo aluno.\n");
		return;
	}

	strcpy(novo->nome, nome);
	strcpy(novo->curso, curso);
	novo->matricula = matricula;

	novo->prox = *cabeca;
	*cabeca = novo;

 	printf("%d - Aluno inserido com sucesso!\n", matricula);
}

void imprime(Aluno **cabeca){
	printf("\n\n========= RELATORIO DE ALUNOS (%s) =========\n", (*cabeca == NULL ? "VAZIO" : "COM DADOS"));
	Aluno *p = *cabeca;
	
	if (p == NULL) {
		printf("Nenhum aluno cadastrado.\n");
	}

	while(p != NULL){
		printf("Matricula: %d\n", p->matricula);
		printf("Nome: %s\n", p->nome);
		printf("Curso: %s\n", p->curso);
		printf("====================\n");
		p = p->prox;
	}
}

Aluno* buscar(int matricula, Aluno **cabeca){
	Aluno *p = *cabeca;

	while(p != NULL){
		if(p->matricula == matricula){
			printf("\n### Aluno encontrado ###\n");
			printf("Matricula: %d\n", p->matricula);
			printf("Nome: %s\n", p->nome);
			printf("Curso: %s\n", p->curso);
			printf("########################\n");
			return p;
		}
		p = p->prox;
	}

	return NULL;
}

Aluno* buscar_anterior(int matricula, Aluno **cabeca){
	Aluno *p = *cabeca;
	Aluno *ant = NULL;

	while(p != NULL){
		if(p->matricula == matricula){
			return ant;
		}
		ant = p;
		p = p->prox;
	}

	return NULL;
}

int remover_elemento(int matricula, Aluno **cabeca){
/*Esse metodo foi desenvolvido para dar clareza a busca e ao entendimento do codigo*/
	Aluno *ant = buscar_anterior(matricula, cabeca);
	Aluno *aluno_a_remover = buscar(matricula, cabeca);

	if(aluno_a_remover == NULL){
		printf("Aluno nao cadastrado na base, remocao falhou!\n");
		return 0;
	}

	if (ant == NULL) {
		*cabeca = aluno_a_remover->prox;
	} else {
		ant->prox = aluno_a_remover->prox;
	}

	free(aluno_a_remover);

	printf("\nMatricula - %d, removida com sucesso\n", matricula);

	return 1;
}

void liberar_lista(Aluno **cabeca) {
	Aluno *curr = *cabeca;
	Aluno *prox;
	while (curr != NULL) {
		prox = curr->prox;
		free(curr);
		curr = prox;
	}
	*cabeca = NULL;
	printf("\nMemoria da lista liberada.\n");
}

void carregar_alunos(Aluno **cabeca) {
	FILE *fp = fopen(NOME_ARQUIVO, "r");
	int matricula;
	char nome[100];
	char curso[100];

	if (fp == NULL) {
		printf("Arquivo '%s' nao encontrado. Iniciando lista vazia.\n", NOME_ARQUIVO);
		return;
	}

	printf("Carregando dados de '%s'...\n", NOME_ARQUIVO);
	while (fscanf(fp, "%d;%99[^;];%99[^\n]\n", &matricula, nome, curso) == 3) {
		insere(nome, curso, matricula, cabeca);
	}
	printf("Carregamento concluido.\n");

	fclose(fp);
}

void salvar_alunos(Aluno **cabeca) {
	FILE *fp = fopen(NOME_ARQUIVO, "w");
	Aluno *p = *cabeca;

	if (fp == NULL) {
		printf("Erro: Nao foi possivel abrir/criar o arquivo '%s' para escrita.\n", NOME_ARQUIVO);
		return;
	}
	
	printf("\nSalvando dados no arquivo '%s'...\n", NOME_ARQUIVO);
	while (p != NULL) {
		fprintf(fp, "%d;%s;%s\n", p->matricula, p->nome, p->curso);
		p = p->prox;
	}
	printf("Dados salvos com sucesso!\n");

	fclose(fp);
}

void exibir_menu() {
	printf("\n--- MENU DE GERENCIAMENTO DE ALUNOS ---\n");
	printf("i -> Inserir novo aluno\n");
	printf("d -> Deletar aluno por matricula\n");
	printf("r -> Relatorio de alunos (imprimir)\n");
	printf("s -> Sair (Salvar e Encerrar)\n");
	printf("---------------------------------------\n");
	printf("Escolha uma opcao: ");
}

void ler_string(char *str, int max_len) {
    if (fgets(str, max_len, stdin) != NULL) {
        size_t len = strlen(str);
        if (len > 0 && str[len - 1] == '\n') {
            str[len - 1] = '\0';
        } else {
            limpar_buffer();
        }
    }
}

void limpar_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int main() {
	
	Aluno *cabeca;
	char opcao;
	
	iniciar(&cabeca);
	carregar_alunos(&cabeca);

	do {
		exibir_menu();
		if (scanf(" %c", &opcao) != 1) {
			limpar_buffer();
			opcao = ' ';
			continue;
		}
		limpar_buffer();

		switch(opcao) {
			case 'i':
			case 'I': {
				char nome[100];
				char curso[100];
				int matricula;
				printf("\n--- INSERIR NOVO ALUNO ---\n");
				printf("Matricula: ");
				if (scanf("%d", &matricula) != 1) {
					printf("Matricula invalida. Tente novamente.\n");
					limpar_buffer();
					break;
				}
				limpar_buffer();
				printf("Nome: ");
				ler_string(nome, 100);
				printf("Curso: ");
				ler_string(curso, 100);

				if (buscar(matricula, &cabeca) != NULL) {
					printf("Erro: Matricula ja cadastrada.\n");
				} else {
					insere(nome, curso, matricula, &cabeca);
				}
				break;
			}
			case 'd':
			case 'D': {
				int matricula;
				printf("\n--- DELETAR ALUNO ---\n");
				printf("Matricula do aluno a ser removido: ");
				if (scanf("%d", &matricula) != 1) {
					printf("Matricula invalida. Tente novamente.\n");
					limpar_buffer();
					break;
				}
				limpar_buffer();
				remover_elemento(matricula, &cabeca);
				break;
			}
			case 'r':
			case 'R':
				imprime(&cabeca);
				break;
			
			case 's':
			case 'S':
				printf("\nOpcao 'S' selecionada. Encerrando o programa...\n");
				break;

			default:
				printf("\nOpcao invalida. Por favor, escolha 'i', 'd', 'r' ou 's'.\n");
				break;
		}

	} while(opcao != 's' && opcao != 'S');

	salvar_alunos(&cabeca);
	
	liberar_lista(&cabeca);

	return 0;
}