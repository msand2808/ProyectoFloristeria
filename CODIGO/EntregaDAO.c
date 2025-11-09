#include"header.h"
#define INSERTARENTREGA "insert into Entrega(idEmpleado, idPedido) values(?,?)"
void insertarEntrega(int idPedido, int idEmpleado){
	int error_conexion;
	
	MYSQL *conexion;
	MYSQL_BIND bind[2];
	MYSQL_STMT *stmt;
	
	error_conexion = conectar(&conexion);
	
	if(!error_conexion){
		stmt = mysql_stmt_init(conexion);
		
			if(stmt == NULL){
			printf("Error al inicializar statement\n");
			
			mysql_stmt_close(stmt);
			mysql_close(conexion);
			return ;
		}
		
		if(mysql_stmt_prepare(stmt, INSERTARENTREGA, strlen(INSERTARENTREGA))!= 0){ //preparando statement
			printf("Error al inicializar la sentencia: %s", mysql_stmt_error(stmt));
			
			mysql_stmt_close(stmt);
			mysql_close(conexion);
			return ;
		}
		
		//configurando el bind
		memset(bind,0, sizeof(bind));
		
		//Configurando nombre (primer parametro)
		bind[0].buffer_type = MYSQL_TYPE_LONG;
		bind[0].buffer = (char*)&idEmpleado;
		
		//Configurando apellido (segundo parametro)
		bind[1].buffer_type = MYSQL_TYPE_LONG;
		bind[1].buffer = (char*) &idPedido;

		if(mysql_stmt_bind_param(stmt, bind)!= 0){
			printf("Error al asociar parametros: %s\n", mysql_stmt_error(stmt));
			
			mysql_stmt_close(stmt);
			mysql_close(conexion);
			return;
		}
		
		if(mysql_stmt_execute(stmt) == 0){
			printf("Registro insertado correctamente\n");
			
			mysql_stmt_close(stmt);
			mysql_close(conexion);			
			return;
		}else{
			printf("Error al insertar: %s", mysql_stmt_error(stmt));
		}
		
		mysql_stmt_close(stmt);
		mysql_close(conexion);
		return FALSE;
		
	}
	
}