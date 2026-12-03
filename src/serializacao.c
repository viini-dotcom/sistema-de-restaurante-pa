#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <cliente_pedido.h>
enum formato { BIN, CSV }

#define result(type) \
	typedef struct { \
       		bool status; \
		type value; \
	} result_##type


void appendStr(char * original, char * appended);

typedef void(*parser)(void *, void (*callback));
typedef void(*fnIO)(FILE * arquivo);
typedef void(*fnBinSerial)(const char *, void *);
typedef void(*fnStrSerial)(const char *, char *);
typedef size_t(*fwrite_fn_ptr)(const void* , size_t , size_t , FILE *);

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

void abrir(formato f, const char * caminhoArquivo, fnIO operacaoIO, void * dados) {
	char * arquivoModo;
	switch (f) {
		case BIN:
			arquivoModo = "r+b";
		case CSV:
			arquivoModo = "r+"
	}
	FILE * arquivo = fopen(caminhoArquivo, arquivoModo);
	operacaoIO(arquivo, dados);
	fclose(arquivo);

}

void formatoEscolha(formato f, fnBinSerial fnBin, fnStrSerial fnCsv, const char * caminhoArquivo, void * dados) {
	switch(f) {
		case (BIN):
			caminhoArquivo = appendStr(caminhoArquivo, ".bin");
			abrir(f, caminhoArquivo, fnBin, dados);
			break;
		case (CSV):
			caminhoArquivo = appendStr(caminhoArquivo, ".csv");
			abrir(f, caminhoArquivo, fnCsv, (char *) dados)
			break;
	}
}


void salvarBin(const char * caminhoArquivo * arquivo, void * dados) {
	size_t total, write;
	total = sizeof(vetor);
	write = fwrite(vetor, sizeof* vetor, total, arquivo);
	printf("\n %zu  do total de %zu foram escritos no arquivo %s \n", write, total, caminhoArquivo);
}

void salvarCsv(FILE * arquivo, char * arquivoConteudo) {

}

void salvar(formato format, const char * caminhoArquivo, void * dados) {
	formatoEscolha(format, &salvarBin, &salvarCsv, caminhoArquivo, dados);
}

void salvarClientes(formato format, struct cliente clientes[]) {
	salvar(format, "clientes", (void *) clientes);
}

void salvarPedido(formato format, struct pedido pedidos[]) {
	salvar(format, "pedidos", (void *) pedidos);
}

void * ler(const char * caminhoArquivo, size_t bytesTamanho, size_t read, size_t total) {
	FILE * arquivo = fopen(caminhoArquivo, "rb");
	size_t read;
	void * vetor;

	read = fread(vetor, bytesTamanho, read, total, arquivo);
	fclose("\n %zu do total de %zu foram lidos do arquivo %s \n", read, total, caminhoArquivo);
}

void lerClientes(struct cliente clientes, size_t read, size_t total) {
	ler("clientes.bin", clientes, read, total);
}
void lerPedidos(struct pedido pedidos, size_t read, size_t total) {
	ler("pedidos.bin", pedidos, read, total);
}