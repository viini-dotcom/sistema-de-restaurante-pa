#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <cliente_pedido.h>

#define result(type) \
	typedef struct { \
       		bool status; \
		type value; \
	} result_##type


enum formato { BIN, CSV }


typedef void(*parser)(void *, void (*callback));
typedef void(*fnIO)(FILE * arquivo, void * dados);
typedef void(*fnBinSerial)(const char *, void *);
typedef void(*fnStrSerial)(const char *, char *);

typedef struct {
	
} encoder;

typedef struct {

} decoder;

typedef struct {
	encoder e;
	decoder d;
	parser p;
} codec;

void parse(char* csvText, void (*cb)(char) ) {
	bool endOfLine = false;
	int i = 0;
	while (true){
		char c = csvText[i];
		if (c == '\0') break; 

		printf("%c", c);
		
		(*cb)(c);

		i++;
	}
	printf("End of parse.\n");
}

char * clienteParaCsv(struct cliente c, char * string) {
	char * clienteCsv;
	sprintf(clienteCsv, "%d, %s, %s, %d", c.codigo, c.nome, c.endereço, c.telefone);
	return clienteCsv;

}
char * pedidoParaCsv(struct pedido p, char * string) {
	char * pedidoCsv;
	char * clienteCsv = clienteParaCsv(p.c);
	sprintf(pedidoCsv, "%s, %s, %d, %d, %s, %f, %s", p.codigo, clienteCsv, p.quantidade, p.quantidade, p.receita, p.data, p.valor, p.status);
	return pedidoCsv;
}

void abrir(formato f, const char * caminhoArquivo, fnIO operacaoIO, void * dados) {
	char * arquivoModo;
	arquivoModo = "r+"

	if (f == BIN) arquivoModo = strcat(caminhoArquivo, "b");
	
	FILE * arquivo = fopen(caminhoArquivo, arquivoModo);
	operacaoIO(arquivo, dados);
	fclose(arquivo);

}

void formatoEscolha(formato f, fnBinSerial fnBin, fnStrSerial fnCsv, const char * caminhoArquivo, void * dados) {
	switch(f) {
		case (BIN):
			caminhoArquivo = strcat(caminhoArquivo, ".bin");
			abrir(f, caminhoArquivo, fnBin, dados);
			break;
		case (CSV):
			caminhoArquivo = strcat(caminhoArquivo, ".csv");
			abrir(f, caminhoArquivo, fnCsv, (char *) dados)
			break;
	}
}


void salvarBin(FILE * arquivo, void * dados) {
	size_t total, write;
	total = sizeof(vetor);
	write = fwrite(vetor, sizeof* vetor, total, arquivo);
	printf("\n %zu  do total de %zu foram escritos no arquivo %s \n", write, total, caminhoArquivo);
}

void salvarCsv(FILE * arquivo, char * arquivoConteudo) {
	
}

void salvar(formato format, const char * caminhoArquivo, void * dadosPreenchidos) {
	formatoEscolha(format, &salvarBin, &salvarCsv, caminhoArquivo, dadosPreenchidos);
}

void salvarClientes(formato format, struct cliente clientes[]) {
	salvar(format, "clientes", (void *) clientes);
}

void salvarPedidos(formato format, struct pedido pedidos[]) {
	salvar(format, "pedidos", (void *) pedidos);
}



void lerBin(FILE * arquivo, void * dadosVazios) {
	size_t total, arquivoTamanho, lido;
	
	fseek(arquivo, 0L, SEEK_END);
	arquivoTamanho = ftell(arquivo);
	
	total = arquivoTamanho / sizeof(dadosVazios[0]);

	lido = fread(dadosVazios, sizeof dadosVazios[0], elementosQtd, arquivo);
	printf("\n %zu do total de %zu foram lidos do arquivo %s \n", lido, total, caminhoArquivo);
}

void lerCsv(FILE * arquivo, char * dadosVazios) {
}

void ler (formato format, const char * caminhoArquivo, void * dadosVazios) {
	formatoEscolha(format, &lerBin, &lerCsv, caminhoArquivo, dadosVazios)
}

void lerClientes(formato format, struct cliente clientes, void * dadosVazios) {
	ler(format, "clientes", clientes, dadosVazios);
}
void lerPedidos(formato format, struct pedido pedidos, void * dadosVazios) {
	ler(format, "pedidos", pedidos, dadosVazios);
}

//void * ler(const char * caminhoArquivo, size_t bytesTamanho, size_t read, size_t total) {
//	FILE * arquivo = fopen(caminhoArquivo, "rb");
//	size_t read;
//	void * vetor;
//
//	read = fread(vetor, bytesTamanho, read, total, arquivo);
//	printf("\n %zu do total de %zu foram lidos do arquivo %s \n", read, total, caminhoArquivo);
//}