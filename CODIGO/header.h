#ifndef HEADER_H
#define HEADER_H

	#include<stdio.h>
	#include<stdlib.h>
	#include<string.h>
	#include<mysql.h>
	
	#define FALSE 0
	#define TRUE 1
	
	#define HOST "localhost"
	#define PORT 3306
	#define USERNAME "root"
	#define PASSWORD "2004"
	#define DATABASE "floristeria"
	
	typedef struct{
		int idCliente;
		char nombre[100];
		char apellido[100];
		char telefono[10];

	}Cliente;
	
	typedef struct{
		int idEmpleado;
		char nombre[100];
		char apellid[100];
		char telefono[10];
	}Empleado;
	
	int conectar(MYSQL **conexion);
	void realizarPedido(int idArray[100], int numArreglos, int idCliente);
	
	//ClienteDAO
	short insertarCliente(Cliente *nuevo);
	short eliminarUsuario(int idUsuario);
	short listarTodosClientes();
	short actualizarCliente(int idCliente, char telefono[10]);
	
	//PedidoArreglo
	void insertarPedido(int idCliente, char direccion[250], char detalles[250], int idArray[50], int cantArreglos[50], int cantElem);
	void listarPedidosPendientes();
	void listarPedidos();
	void marcarPedidoEntregad(int idPedido);
	void insertarArreglo(char tipoFlor[50], float precio);
	void listarArreglos();
	void actualizarPrecioArreglo(int idArreglo, float precio);
	void eliminarArreglo(int idArreglo);
	
	//EmpleadoDAO
	short insertarEmpleado(Cliente *nuevo);
	short eliminarEmpleado(int idUsuario);
	short listarTodosEmpleados();
	short actualizarEmpleado(int idCliente, char telefono[10]);
	
	//EntregaDAO
	void insertarEntrega(int idPedido,int idEmpleado);
	
	//PagoDAO
	void insertarPago(int idPedido, float precio);
	short listarPagosParam(short filtroPagado);
	void updatePago(int idPedido);
	
	
#endif