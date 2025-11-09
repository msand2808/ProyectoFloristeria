#include "header.h"
/* run this program using the console pauser or add your own getch, system("pause") or input loop */

int menu();
int menuflores();
Cliente *crearCliente();

int main(int argc, char *argv[]) {
	while(1){
		int opc = menu(); //menu
			
			switch(opc){
				case 0:{ //salir
					return 0; 
				}
				
				case 1:{ //Pedir flor
					//Primero se pide el id del Cliente
					printf("Ingrese su id de cliente: ");
					//Datos del pedido
					int idCliente = 0; //id de cliente
					int idArray[50]; //array de ids de arreglos
					int cantArreglosArray[50]; //array de cantidad de arreglos por id
					int i = 0; //indice y i+1 cantidad de elementos en total
					char direccion[250]; //direccion de entrega
					char detalles[250];  //detalles de la direccion
					
					
					int idArreglo = -1;
					int cantArreglos = -1;
					
					
					if(scanf("%d", &idCliente) == 0 || idCliente == 0){ //revisando si no tiene entrada invalida	
						printf("Entrada no valida\n");
						break;
					}
					
					
					
					
					while(idArreglo != FALSE){
						
							idArreglo = menuflores(); //pedir el id del arreglo de flores
							
							if(idArreglo == FALSE)
								break;
							
							printf("Ingrese la cantidad de Arreglos que desea de esta flor: ");
							
							if(scanf("%d", &cantArreglos) == 0 || cantArreglos < 0){
								printf("Entrada invalida!!\n");
								break;
							}
							
							idArray[i] = idArreglo; //agregando ids para el Array
							cantArreglosArray[i] = cantArreglos;
							
							
							i++;
							
					}
					
					if(idArreglo == FALSE && i == 0){
						printf("Pedido cancelado!!\n");
						break;
					}
					
					
					getchar();
					
					printf("Ingrese la direccion de su pedido: ");
					
					fgets(direccion, 250, stdin);
					
					direccion[strcspn(direccion, "\n")] = '\0';
					
					printf("Ingrese los detalles de su direccion (puede ser vacio): ");
					
					fgets(detalles, 250, stdin);
					
					detalles[strcspn(detalles, "\n")] = '\0';
					
					insertarPedido(idCliente, direccion, detalles, idArray, cantArreglosArray,i);
					
					break;
				}
				
				case 2:{ //Ingresar Nuevo Cliente
				
				Cliente *nuevo = crearCliente();
				
				insertarCliente(nuevo);
				
					break;
				}
				
				case 3:{ //Eliminar Cliente
					int idEliminar = -1; //id de usuario a eliminar
					
					printf("Ingrese el id del usuario a eliminar: \n"); //pidiendo id del usuario a eliminar
					
					if(scanf("%d", &idEliminar) == 0 || idEliminar <= 0){ //
						printf("ID invalido!!\n");
						break;
					}
					
					eliminarUsuario(idEliminar);
					
					break;
				}
				
				case 4:{ //Listar Clientes
				
					listarTodosClientes();
					break;
				}
				
				case 5:{ //actualizar Clientes
					
					int idActualizar = -1;
					
					printf("Ingrese el id del cliente a modificar: \n");
					
					if(scanf("%d", &idActualizar) == 0|| idActualizar <= 0){
						printf("ID invalido!!\n");
						break;
					}
					
					getchar();
					
					char telefononuevo[10];
					printf("Ingrese el nuevo numero de telefono: \n");
					fgets(telefononuevo,10, stdin);
					telefononuevo[strcspn(telefononuevo,"\n")] = '\0';
					
					actualizarCliente(idActualizar, telefononuevo);
					
					break;
				}
				
				case 6:{ //Insertar Empleado
				Cliente *nuevo = crearCliente();
				
				insertarEmpleado(nuevo);
					break;
				}
				
				case 7:{ //Eliminar Empleado
				int idEliminar = -1; //id de usuario a eliminar
					
					printf("Ingrese el id del empleado a eliminar: \n"); //pidiendo id del usuario a eliminar
					
					if(scanf("%d", &idEliminar) == 0 || idEliminar <= 0){ //
						printf("ID invalido!!\n");
						break;
					}
					
					eliminarEmpleado(idEliminar);
					break;
				}
				
				case 8:{ //Listar Empleados
				listarTodosEmpleados();
					break;
				}
				
				case 9:{ //Actualizar datos de empleado
					int idActualizar = -1;
					
					printf("Ingrese el id del Empleado a modificar: \n");
					
					if(scanf("%d", &idActualizar) == 0|| idActualizar <= 0){
						printf("ID invalido!!\n");
						break;
					}
					
					getchar();
					
					char telefononuevo[10];
					printf("Ingrese el nuevo numero de telefono: \n");
					fgets(telefononuevo,10, stdin);
					telefononuevo[strcspn(telefononuevo,"\n")] = '\0';
					
					actualizarEmpleado(idActualizar, telefononuevo);
					break;
				}
				
				case 10:{ //Asociar Empleado con Pedido Pendiente
				
				listarPedidosPendientes();
				
				int idEmpleado = -1;
					
					printf("Ingrese el id del empleado que desea asociar a un pedido: ");
					
					if(scanf("%d", &idEmpleado) == 0|| idEmpleado <= 0) {
						printf("Entrada invalida!!\n");
						break;
					}
					
				int idPedido = -1;
				
					printf("Ingrese el id del pedido al cual desea asociar al empleado: ");
					
					if(scanf("%d", &idPedido) == 0|| idPedido <= 0) {
						printf("Entrada invalida!!\n");
						break;
					}
					
					insertarEntrega(idPedido,idEmpleado);
					
					
					
				
					break;
				}
				
				case 11:{ //Listar todos sus pedidos
					listarPedidos();

					break;
				}
				
				case 12:{ //Marcar Pedido como entregado
					listarPedidosPendientes();
					
					printf("De esos pedidos pendientes, ingrese el id del que quiere marcar como entregado: ");
					
					int idPedido =0;
					
					if(scanf("%d", &idPedido) == 0||idPedido <= 0){
						printf("Entrada invalida!!\n");
						break;
					}
					
					marcarPedidoEntregado(idPedido);
					
					break;
				}
				
				case 13:{ //Listar pedidos pagados
					listarPagosParam(1);
					break;
				}
				
				case 14:{ //Listar pedidos pendientes de pago
					listarPagosParam(0);
					break;
				} 

				case 15:{ //Reportar pedido como pagado
					printf("Ingrese el id del pedido: ");
					int idPedido = 0;
					if(scanf("%d", &idPedido) == 0 || idPedido <=0){
						printf("Entrada invalida!!\n");
						break;
					}
					
					updatePago(idPedido);
					
					break;
				}
				
				case 16:{ //Insertar Arreglo
					getchar();
					printf("Ingrese el tipo de flor que desea agregar: ");
					char tipoFlor[50];
					
					fgets(tipoFlor,50,stdin);
					
					tipoFlor[strcspn(tipoFlor,"\n")] = '\0';
					
					printf("Ingrese el precio del Arreglo: ");
					float precio;
					
					scanf("%f", &precio);
					
					getchar();
					
					insertarArreglo(tipoFlor,precio);
					
					
					break;
				}
				
				case 17:{ //Eliminar Arreglo
					listarArreglos();
					printf("Ingrese el id del arreglo a eliminar: ");
					
					int idArreglo = 0;
					
					if(scanf("%d", &idArreglo) == 0|| idArreglo <=0){
						printf("Entrada invalida\n");
						
						break;
					}
					
					eliminarArreglo(idArreglo);
					
					break;
				}
				
				case 18:{ //Actualizar Arreglo
				
					listarArreglos();
					
					printf("Ingrese el id del arreglo a actualizar: ");
					int idArreglo = 0;
					
					if(scanf("%d", &idArreglo) == 0|| idArreglo <=0){
						printf("Entrada invalida\n");
						
						break;
					}
					
					printf("Ingrese el precio nuevo: ");
					float precio;
					if(scanf("%f", &precio) == 0 || precio <= 0){
						printf("precio invalido");
						break;
					}
					
					actualizarPrecioArreglo(idArreglo, precio);
					
					break;
				}
				
				case 19:{ //Listar Arreglos
			    	listarArreglos();
					break;
				}
		}
		
			
	}
	return 0;
}


int menu(){
	
	int opc = 0;
	
//	printf("%-20s |\n", "hola");
	
	printf(" -----------------------------------------\n");
	printf("|BIENVENIDO AL SISTEMA DE LA FLORISTERIA!!|\n");
	printf(" -----------------------------------------\n");
	printf("|0. Salir                                 |\n");
	printf("|1. Pedir Flores                          |\n");
	printf(" -----------------------------------------\n");	
	printf("|          Funciones de Clientes          |\n");
	printf(" -----------------------------------------\n");		
	printf("|2. Ingresar Cliente                      |\n");
	printf("|3. Eliminar Cliente                      |\n");
	printf("|4. Listar Clientes                       |\n");
	printf("|5. Actualizar datos de Cliente           |\n");	
	printf(" ----------------------------------------- \n");
	printf("|         Funciones de Empleados          |\n");
	printf(" -----------------------------------------\n");		
	printf("|6. Ingresar Empleado                     |\n");
	printf("|7. Eliminar Empleado                     |\n");
	printf("|8. Listar Empleado                       |\n");
	printf("|9. Actualizar datos de Empleado          |\n");
	printf("|10. Asociar Empleado con pedido pendiente|\n");
	printf(" ----------------------------------------- \n");
	printf("|         Funciones de Pedidos            |\n");	
	printf(" ----------------------------------------- \n");	
	printf("|11. Listar Pedidos                       |\n");
	printf("|12. Marcar Pedido como Entregado         |\n");	
	printf(" ----------------------------------------- \n");
	printf("|         Funciones de Pagos              |\n");
	printf(" ----------------------------------------- \n");	
	printf("|13. Listar Pagos realizados              |\n");
	printf("|14. Listar Pagos pendientes              |\n");	
	printf("|15. Reportar pedido como pagado          |\n");
	printf(" ----------------------------------------- \n");
	printf("|         Funciones de Arreglos           |\n");
	printf(" ----------------------------------------- \n");	
	printf("|16. Insertar Nuevo arreglo               |\n");
	printf("|17. Eliminar Arreglo                     |\n");	
	printf("|18. Actualizar Precio de Arreglo         |\n");
	printf("|19. Listar Arreglos disponibles          |\n");
	printf(" ----------------------------------------- \n");
	
	printf("Ingrese la opcion deseada: ");
	
	if(scanf("%d", &opc) == 0 || opc < 0) {
		printf("Entrada invalida ");
		return 0;
	}
	
	return opc;
	
}

int menuflores(){
	int opc = 0;
	/*
	printf(" --------------------------\n");
	printf("|      Lista de Flores     |\n");
	printf(" --------------------------\n");
	printf("|  0. Nada (salir)         |\n");
	printf("|  1. Rosas rojas          |\n");
	printf("|  2. Tulipanes amarillos  |\n");
	printf("|  3. Lirios               |\n");
	printf("|  4. Orquideas moradas    |\n");
	printf("|  5. Girasoles            |\n");
	printf("|  6. Claveles mixtos      |\n");
	printf("|  7. Jazmin               |\n");
	printf("|  8. Margarita            |\n");
	printf("|  9. Hortensias           |\n");
	printf("| 10. Gerberas             |\n");
	printf("| 11. Peoneas              |\n");
	printf("| 12. Gardenias            |\n");
	printf("| 13. Narciso              |\n");
	printf("| 14. Iris                 |\n");
	printf("| 15. Calendula            |\n");
	printf("| 16. Gladiolo             |\n");
	printf("| 17. Lirio de los Valles  |\n");
	printf("| 18. Guisante de olor     |\n");
	printf("| 19. Loto                 |\n");
	printf("| 20. Violetas             |\n");
	printf("| 21. Impatiens            |\n");
	printf("| 22. Bugambilia           |\n");
	printf("| 23. Lirio de cala        |\n");
	printf("| 24. Ranunculo            |\n");
	printf("| 25. Milenrama            |\n");
	printf("| 26. Asiano               |\n");
	printf("| 27. Azafran              |\n");
	printf("| 28. Dalia                |\n");
	printf("| 29. Camelia              |\n");
	printf("| 30. Flor de pascua       |\n");
	printf(" --------------------------\n");
*/

	listarArreglos();
	
	printf("Ingrese la opcion deseada (0 para no continuar o salir): ");
	
	if(scanf("%d", &opc) == 0 ||opc < 0 || opc > 30){
		printf("Entrada Invalida.\n");
		return FALSE;
	}
		
	return opc;
}

Cliente *crearCliente(){
	
	Cliente *nuevo = (Cliente*) calloc(sizeof(Cliente), 1);
	
	getchar();
	
	//Pidiendo nombre
	printf("Ingrese el nombre: ");
	fgets(nuevo->nombre,100,stdin);
	
	nuevo->nombre[strcspn(nuevo->nombre , "\n")] = '\0';
	
	//Pidiendo Apellido
	printf("Ingrese el apellido: ");
	fgets(nuevo->apellido, 100, stdin);
	
	nuevo->apellido[strcspn(nuevo->apellido, "\n")] = '\0';
	
	//Pidiendo numero de telefono
	printf("Ingrese el numero de telefono: ");
	fgets(nuevo->telefono, 10, stdin);
	
	nuevo->telefono[strcspn(nuevo->telefono, "\n")] = '\0';
	
	return nuevo;
}