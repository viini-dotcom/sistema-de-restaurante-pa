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


typedef struct {
	void * value;
} csv;



void salvarClientes(const char * caminhoArquivo, struct cliente clientes[]) {
	FILE * clientes = fopen(caminhoArquivo);

	size_t totalClientes, write_clientes;
	totalClientes = sizeof(cliente);
	writeClientes = fwrite(clientes, sizeof* clientes, totalClientes, clientes);
	printf("\n %zu clientes do total de %zu foram escritos no arquivo %s \n", writeClientes, totalClientes, caminhoArquivo);
	fclose(clientes);
}


struct cliente[] lerClientes(const char * caminhoArquivo) {
	struct cliente clientes;
	FILE * clientes = fopen(caminhoArquivo);
	size_t totalClientes;

}
