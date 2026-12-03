#ifndef SERIAL_INCLUDED
#define SERIAL_INCLUDED
enum formato { BIN, CSV }

void salvarClientes(struct cliente clientes[]);
void salvarPedido(struct pedido pedidos[]);
void lerClientes(struct cliente clientes, size_t read, size_t total);
void lerPedidos(struct pedido pedidos, size_t read, size_t total);
#endif