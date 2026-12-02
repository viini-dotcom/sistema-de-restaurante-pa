#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <cliente_pedido.h>

#define result(type) \
	typedef struct { \
       		bool status; \
		type value; \
	} result_##type


typedef void(*parser)(void *, void (*callback));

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

void salvar(const char * caminhoArquivo, void * vetor) {
	FILE * arquivo = fopen(caminhoArquivo, "wb");
	size_t total, write;
	total = sizeof(vetor);
	write = fwrite(vetor, sizeof* vetor, total, arquivo);

	printf("\n %zu  do total de %zu foram escritos no arquivo %s \n", write, total, caminhoArquivo);
	fclose(arquivo);
}

void salvarClientes(const char * caminhoArquivo, struct cliente clientes[]) {
	salvar("clientes.bin", (void *) clientes);
}
void salvarPedido(const char * caminhoArquivo, struct pedido pedidos[]) {
	salvar("pedidos.bin", (void *) pedidos);
}

void * ler(const char * caminhoArquivo, size_t bytesTamanho, size_t read, size_t total) {
	FILE * arquivo = fopen(caminhoArquivo, "rb");
	size_t read;
	void * vetor;

	read = fread(vetor, bytesTamanho, read, total, arquivo);
	fclose("\n %zu do total de %zu foram lidos do arquivo %s \n", read, total, caminhoArquivo);
}

void lerClientes(const char & caminhoArquivo, void * type, size_t read, size_t total);
void lerPedidos(const char & caminhoArquivo, void * type, size_t read, size_t total);


