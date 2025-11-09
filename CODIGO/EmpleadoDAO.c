#include"header.h"
#define INSERTAR_CLIENTE "insert into Empleado (nombre, apellido, telefono) values (?, ?, ?)"
#define ELIMINAR_CLIENTE "delete from Empleado where idEmpleado = ?"
#define CONSULTA_CLIENTE "select idEmpleado, nombre, apellido, telefono from Empleado"
#define ACTUALIZAR_CLIENTE "update Empleado set telefono = ? where idEmpleado = ?"
#define TAM_NOMBRE 100
#define TAM_APELLIDO 100
#define TAM_TELEFONO 10
short insertarEmpleado(Cliente *nuevo){
	int error_conexion;
	unsigned long length[3];
	
	MYSQL *conexion;
	MYSQL_STMT *stmt;
	MYSQL_BIND bind[3];
	
	error_conexion = conectar(&conexion);
	
	if(!error_conexion){
		stmt = mysql_stmt_init(conexion); //iniciando statement
		
		if(stmt == NULL){
			printf("Error al inicializar statement\n");
			
			mysql_stmt_close(stmt);
			mysql_close(conexion);
			return FALSE;
		}
		
		if(mysql_stmt_prepare(stmt, INSERTAR_CLIENTE, strlen(INSERTAR_CLIENTE))!= 0){ //preparando statement
			printf("Error al inicializar la sentencia: %s", mysql_stmt_error(stmt));
			
			mysql_stmt_close(stmt);
			mysql_close(conexion);
			return FALSE;
		}
		
		//configurando el bind
		memset(bind,0, sizeof(bind));
		
		//Configurando nombre (primer parametro)
		bind[0].buffer_type = MYSQL_TYPE_STRING;
		bind[0].buffer = (char*)nuevo->nombre;
		bind[0].buffer_length = TAM_NOMBRE;
		bind[0].length = &length[0];
		
		//Configurando apellido (segundo parametro)
		bind[1].buffer_type = MYSQL_TYPE_STRING;
		bind[1].buffer = (char*) nuevo->apellido;
		bind[1].buffer_length = TAM_APELLIDO;
		bind[1].length = &length[1];
		
		//Configurando telefono (tercer parametro)
		bind[2].buffer_type = MYSQL_TYPE_STRING;
		bind[2].buffer = (char*)nuevo->telefono;
		bind[2].buffer_length = TAM_TELEFONO;
		bind[2].length = &length[2];
		
		if(mysql_stmt_bind_param(stmt, bind)!= 0){
			printf("Error al asociar parametros: %s\n", mysql_stmt_error(stmt));
			
			mysql_stmt_close(stmt);
			mysql_close(conexion);
			return FALSE;
		}
		
		length[0] = strlen(nuevo->nombre);
		length[1] = strlen(nuevo->apellido);
		length[2] = strlen(nuevo->telefono);
		
		if(mysql_stmt_execute(stmt) == 0){
			printf("Registro insertado correctamente\n");
			
			mysql_stmt_close(stmt);
			mysql_close(conexion);			
			return TRUE;
		}else{
			printf("Error al insertar: %s", mysql_stmt_error(stmt));
		}
		
		mysql_stmt_close(stmt);
		mysql_close(conexion);
		return FALSE;
	}
	
	return FALSE;
}

short eliminarEmpleado(int idUsuario){
	
	int error_conexion;
	
	MYSQL *conexion;
	MYSQL_STMT *stmt;
	MYSQL_BIND bind;
	
	error_conexion = conectar(&conexion);
	
	if(!error_conexion){
		stmt = mysql_stmt_init(conexion); //iniciando statement
		
		if(stmt == NULL){
			printf("No se pudo inicializar el statement!\n");
			
			mysql_stmt_close(stmt);
			mysql_close(conexion);
			return FALSE;
		}
		
		if(mysql_stmt_prepare(stmt,ELIMINAR_CLIENTE,strlen(ELIMINAR_CLIENTE))!= 0){
			printf("Error al inicializar Sentencia: %s", mysql_stmt_error(stmt));
			
			mysql_stmt_close(stmt);
			mysql_close(conexion);
			return FALSE;
		}
		
		//configurando bind
		memset(&bind, 0, sizeof(bind));
		
		//configurando parametro de id
		bind.buffer_type = MYSQL_TYPE_LONG;
		bind.buffer = (void*) &idUsuario;
		
		//tratando de configurar parametro
		if(mysql_stmt_bind_param(stmt, &bind) != 0){
			printf("Error al asociar parametros: %s", mysql_stmt_error(stmt));
			
			//mysql_stmt_close(stmt);
			mysql_close(conexion);
			return FALSE;
		}
		
		if(mysql_stmt_execute(stmt) == 0){
			printf("Registro eliminado correctamente!\n");
			mysql_stmt_close(stmt);
			mysql_close(conexion);
			return TRUE;
		}else{
			printf("Error al eliminar: %s", mysql_stmt_error(stmt));
			
			mysql_stmt_close(stmt);
			mysql_close(conexion);
			return FALSE;
		}
		
	}
	else{
		printf("Error al conectarse a la BD!\n");
		return FALSE;
	}
	
}

short listarTodosEmpleados(){
	
	int error_conexion;
	MYSQL *conexion;
	MYSQL_STMT *stmt;
	MYSQL_BIND result[4];
	unsigned long length[3];
	
	error_conexion = conectar(&conexion);
	
	if(!error_conexion){
		stmt = mysql_stmt_init(conexion);
		
		if(stmt ==NULL ){
			printf("No se pudo inicializar el statement");
					//mysql_stmt_close(stmt);
		mysql_close(conexion);
		}
		
		if(mysql_stmt_prepare(stmt, CONSULTA_CLIENTE, strlen(CONSULTA_CLIENTE))!= 0){
			printf("Error al preparar: %s", mysql_stmt_error(stmt));
			mysql_stmt_close(stmt);
			mysql_close(conexion);
		}
		
		if(mysql_stmt_execute(stmt) != 0){
			printf("Error al ejecutar: %s", mysql_stmt_error(stmt));
			mysql_stmt_close(stmt);
			mysql_close(conexion);
		}
		
		memset(result, 0, sizeof(result));
		//variables que reciben datos
		int idCliente;
		char nombre[100], apellido[100], telefono[10];
		
		//Respuesta ID
		result[0].buffer_type= MYSQL_TYPE_LONG;
		result[0].buffer = (void *) &idCliente;
		result[0].is_null = 0;
		result[0].length = 0;
		
		//Respuesta Nombre
		result[1].buffer_type = MYSQL_TYPE_STRING;
		result[1].buffer = (void*) nombre;
		result[1].buffer_length = sizeof(nombre);
		result[1].length = &length[0];
		
		//Respuesta Apellido
		result[2].buffer_type = MYSQL_TYPE_STRING;
		result[2].buffer = (void*) apellido;
		result[2].buffer_length = sizeof(apellido);
		result[2].length = &length[1];
		
		//Respuesta telefono
		result[3].buffer_type = MYSQL_TYPE_STRING;
		result[3].buffer = (void*) telefono;
		result[3].buffer_length = sizeof(telefono);
		result[3].length = &length[2];
		
		if(mysql_stmt_bind_result(stmt, result)!= 0 ){
			printf("Error al asociar resutlados: %s", mysql_stmt_error(stmt));
			mysql_stmt_close(stmt);
			mysql_close(conexion);
			return FALSE;
			
		}
		
		if(mysql_stmt_store_result(stmt) != 0){
			printf("Error al almacenar resultado: %s", mysql_stmt_error(stmt));
			mysql_stmt_close(stmt);
			mysql_close(conexion);
		}
		
		printf("\n--- Empleados ---\n");
		while(mysql_stmt_fetch(stmt) == 0){
			printf("ID EMPLEADO: %d\n", idCliente);
			printf("Nombre: %s\n", nombre);
			printf("Apellido: %s\n", apellido);
			printf("Telefono: %s\n", telefono);
			printf("------------\n");
		}
		
		mysql_stmt_free_result(stmt);
		mysql_stmt_close(stmt);
		mysql_close(conexion);
	
		return TRUE;
		
	}		
	
}

short actualizarEmpleado(int idCliente, char telefono[10]){
	int error_conexion;
	
	MYSQL *conexion;
	MYSQL_BIND bind[2];
	MYSQL_STMT *stmt;
	unsigned long length;
	
	
	error_conexion = conectar(&conexion);
	
	if(!error_conexion){
		stmt = mysql_stmt_init(conexion);
			
			if(stmt == NULL){
				printf("No se pudo inicializar el statement\n");
				mysql_close(conexion);
				return FALSE;
			}
			
			if(mysql_stmt_prepare(stmt,ACTUALIZAR_CLIENTE,strlen(ACTUALIZAR_CLIENTE))!= 0){
				printf("Error al preparar el statement: %s\n", mysql_stmt_error(stmt));
				mysql_stmt_close(stmt);
				mysql_close(conexion);
				return FALSE;
			}
			
			//Configurando Bind
			memset(bind, 0, sizeof(bind));
			
			bind[1].buffer_type = MYSQL_TYPE_LONG;
			bind[1].buffer = (void*) &idCliente;
			
			bind[0].buffer_type = MYSQL_TYPE_STRING;
			bind[0].buffer = (void*) telefono;
			bind[0].buffer_length = TAM_TELEFONO;
			bind[0].length = &length;
			
			if(mysql_stmt_bind_param(stmt,bind)!= 0){
				printf("Error al asociar parametros!: %s\n", mysql_stmt_error(stmt));
				mysql_stmt_close(stmt);
				mysql_close(conexion);
				return FALSE;
			}
			
			length = strlen(telefono);
			
			if(mysql_stmt_execute(stmt) != 0){
				printf("No se pudo ejecutar: %s\n", mysql_stmt_error(stmt));
				mysql_stmt_close(stmt);
				mysql_close(stmt);
				return FALSE;
			}else{
				printf("Registro actualizado correctamente!!\n");
				mysql_stmt_close(stmt);
				mysql_close(conexion);
				return TRUE;
			}
			
			
	}else{
		printf("No se pudo conectar a la BD");
		
		return FALSE;
	}
	
}
