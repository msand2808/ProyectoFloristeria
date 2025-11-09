#include"header.h"
#define INSERTARPEDIDOARREGLO "insert into pedidoarreglo (idPedido, idArreglo, cantArreglos) values (?,?,?)"
#define INSERTARPEDIDO "insert into PEDIDO (idCliente, direccion, detalles) values (?, ?, ?)"
#define RECIBIRPRECIO "select precio from arreglo where idArreglo = ?"
#define ACTUALIZARPRECIOPEDIDO "update pedido set total = ? where idPedido = ?"
#define LISTAPEDIDOPENDIENTE "select p.idPedido, p.direccion, p.detalles, p.total, c.nombre, c.apellido from pedido p inner join Cliente c on c.idCliente = p.idCliente where p.estado = 'Pendiente'"
#define LISTARPEDIDOS "select p.idPedido, p.direccion, p.detalles, p.total,p.estado, c.nombre, c.apellido from pedido p inner join Cliente c on c.idCliente = p.idCliente"
#define ENTREGARPEDIDO "update pedido set estado = ? where idPedido = ?"
#define INSERTARARREGLO "insert into arreglo(tipoFlor, precio) values(?, ?)"
#define LISTARARREGLOS "select idArreglo, tipoFlor, precio from arreglo"
#define ACTUALIZARARREGLO "update arreglo set precio = ? where idArreglo = ?"
#define ELIMINARARREGLO "delete from arreglo where idArreglo = ?"
#define TAM_CADENA 250
void insertarPedidoArreglo(int idPedido, int idArreglo, int cantArreglos){
	
	int error_conexion;
	
	MYSQL *conexion;
	MYSQL_STMT *stmt;
	MYSQL_BIND bind[3];
	
	error_conexion = conectar(&conexion);
	
	if(!error_conexion){
		stmt = mysql_stmt_init(conexion);
		
		if(stmt == 	NULL){
			printf("No se pudo iniciar el statement: %s\n", mysql_stmt_error(stmt));
			
			mysql_close(conexion);
			return;
		}
		
		if(mysql_stmt_prepare(stmt,INSERTARPEDIDOARREGLO,strlen(INSERTARPEDIDOARREGLO))!=0){
			printf("No se pudo preparar el statement: %s\n", mysql_stmt_error(stmt));
			return;
		}
		
		memset(bind, 0, sizeof(bind));
		
		bind[0].buffer_type = MYSQL_TYPE_LONG;
		bind[0].buffer = (void *) &idPedido;
		
		bind[1].buffer_type = MYSQL_TYPE_LONG;
		bind[1].buffer = (void *) &idArreglo;
		
		bind[2].buffer_type = MYSQL_TYPE_LONG;
		bind[2].buffer = (void*) &cantArreglos;
		
		if(mysql_stmt_bind_param(stmt,bind)!=0){
			printf("No se pudieron asociar los parametros: %s\n", mysql_stmt_error(stmt));
			return;
		}
		
		
		if(mysql_stmt_execute(stmt)==0){
			printf("Insertado correctamente!\n");
			
		}else{
			printf("No se pudo insertar: %s\n", mysql_stmt_error(stmt));
		}
		
		mysql_stmt_close(stmt);
		mysql_close(conexion);
		
		
	}else{
		printf("No se pudo conectar!\n");
		return;
	}
	
}

float getPrecioArreglo(int idArreglo){
	
	int error_conexion = 0;
	
	MYSQL *conexion;
	MYSQL_STMT *stmt;
	MYSQL_BIND result;
	MYSQL_BIND bind;
	
	error_conexion = conectar(&conexion);
	
	if(!error_conexion){
		stmt = mysql_stmt_init(conexion);
		if(stmt == NULL){
			printf("No se pudo iniciar statement: %s\n", mysql_stmt_error(stmt));
			return 0.0;
		}
		
		if(mysql_stmt_prepare(stmt,RECIBIRPRECIO,strlen(RECIBIRPRECIO))!=0){
			printf("No se pudo preparar statement: %s\n", mysql_stmt_error(stmt));
			
			return 0.0;
		}
		
		memset(&bind, 0, sizeof(bind));
		
		bind.buffer_type = MYSQL_TYPE_LONG;
		bind.buffer = (void*) &idArreglo;
		
		if(mysql_stmt_bind_param(stmt, &bind)){
			printf("Error al asociar parametros: %s\n", mysql_stmt_error(stmt));
			return 0.0;
		}
		
		if(mysql_stmt_execute(stmt) != 0){
			printf("Error al ejecutar: %s\n", mysql_stmt_error(stmt));
			return 0.0;
		}
		
		float precio = 0.0;
		memset(&result,0,sizeof(result));
		
		result.buffer_type = MYSQL_TYPE_FLOAT;
		result.buffer = (void *)&precio;
		
		if(mysql_stmt_bind_result(stmt, &result)!=0){
			printf("No se pudo asociar resultados: %s\n", mysql_stmt_error(stmt));
			return 0.0;
		}
		
		if(mysql_stmt_fetch(stmt) == 0){
			return precio;
		}
		
		return 0.0;
	}
}

void actualizarPrecioPedido(int idPedido, float precio){
	int error_conexion;
	
	MYSQL *conexion;
	MYSQL_BIND bind[2];
	MYSQL_STMT *stmt;
	
	error_conexion = conectar(&conexion);
	
	if(!error_conexion){
		stmt = mysql_stmt_init(conexion);
		
		if(stmt == NULL){
			printf("No se pudo inicializar el statement: %s", mysql_stmt_error(stmt));
			return;
		}
		
		if(mysql_stmt_prepare(stmt, ACTUALIZARPRECIOPEDIDO, strlen(ACTUALIZARPRECIOPEDIDO))!= 0){
			printf("No se pudo preparar el statement: %s", mysql_stmt_error(stmt));
			return;
		}
		
		memset(bind, 0, sizeof(bind));
		
		bind[0].buffer_type = MYSQL_TYPE_FLOAT;
		bind[0].buffer = (void*) &precio;
		
		bind[1].buffer_type = MYSQL_TYPE_LONG;
		bind[1].buffer = (void*)&idPedido;
		
		if(mysql_stmt_bind_param(stmt, bind)!= 0){
			printf("No se pudieron asociar parametros: %s\n", mysql_stmt_error(stmt));
			return;
		}
		
		if(mysql_stmt_execute(stmt) == 0){
			printf("Precio actualizado!\n");
			
		}
		
		mysql_stmt_close(stmt);
		mysql_close(conexion);
		return;
		
	}
	
}

void insertarPedido(int idCliente, char direccion[250], char detalles[250], int idArray[50], int cantArreglos[50], int cantElem){
	
	int error_conexion;
	
	MYSQL *conexion;
	MYSQL_STMT *stmt;
	MYSQL_BIND bind[3];
	
	unsigned long length[2];
	
	
	error_conexion = conectar(&conexion);
	
	if(!error_conexion){
		stmt = mysql_stmt_init(conexion);
		
		if(stmt == NULL){
			printf("No se pudo inicializar el statement!");
			
			return;
		}
		
		if(mysql_stmt_prepare(stmt,INSERTARPEDIDO, strlen(INSERTARPEDIDO))!=0){
			printf("No se pudo preparar la consulta!!\n");
			return;
		}
		
		memset(bind, 0, sizeof(bind));
		
		bind[0].buffer_type = MYSQL_TYPE_LONG;
		bind[0].buffer = (void *) &idCliente;
		
		bind[1].buffer_type = MYSQL_TYPE_STRING;
		bind[1].buffer = (void *) direccion;
		bind[1].buffer_length = TAM_CADENA;
		bind[1].length = &length[0];
		//bind[1].is_null = 0;
		
		bind[2].buffer_type = MYSQL_TYPE_STRING;
		bind[2].buffer = (void *) detalles;
		bind[2].buffer_length = TAM_CADENA;
		bind[2].length = &length[1];
		//bind[2].is_null = 1;
		
		if(mysql_stmt_bind_param(stmt,bind)!=0){
			printf("No se pudieron asociar parametros!!: ");
			return;
		}
		
		length[0] = strlen(direccion);
		length[1] = strlen(detalles);
		
		if(mysql_stmt_execute(stmt) == 0){
			printf("Pedido Insertado Correctamente!");
			
			int id = (int) mysql_insert_id(conexion);
			
			//printf("ID agregado: %d\n", id);
			mysql_stmt_close(stmt);
			mysql_close(conexion);
			
			for(int i = 0; i<cantElem; i++){
				insertarPedidoArreglo(id,idArray[i],cantArreglos[i]);
			}
			
			float precio = 0.0;
			
			for(int i = 0; i<cantElem; i++){
				precio+=cantArreglos[i]*getPrecioArreglo(idArray[i]);
			}
			
			
			actualizarPrecioPedido(id,precio);
			insertarPago(id,precio);
			
			return;
		}
		mysql_stmt_close(stmt);
		mysql_close(conexion);
		return;
		
		
	}
		return;

	
}

void insertarArreglo(char tipoFlor[50], float precio){
	int error_conexion;
	MYSQL *conexion;
	MYSQL_STMT *stmt;
	MYSQL_BIND bind[2];
	unsigned long length[1];
	error_conexion = conectar(&conexion);
	
	if(!error_conexion){
		stmt = mysql_stmt_init(conexion);
		
		if(stmt == NULL){
			printf("No se pudo inicializar el statement!!\n");
			
			mysql_close(conexion);
			return;
		}
		
		if(mysql_stmt_prepare(stmt,INSERTARARREGLO,strlen(INSERTARARREGLO) )!= 0){
			printf("No se pudo preparar el statement!!\n");
			
			return;
		}
		
		memset(bind, 0, sizeof(bind));
		
		length[0] = strlen(tipoFlor);
		
		bind[0].buffer_type = MYSQL_TYPE_STRING;
		bind[0].buffer = (void *) tipoFlor;
		bind[0].length = &length[0];
		bind[0].buffer_length = 50;
		
		bind[1].buffer_type= MYSQL_TYPE_FLOAT;
		bind[1].buffer = (void *)&precio;
		
		if(mysql_stmt_bind_param(stmt, bind)!= 0){
			printf("No se pudieron asociar parametros!!\n");
			
			mysql_stmt_close(stmt);
			mysql_close(conexion);
			return;
		}
		
		if(mysql_stmt_execute(stmt) == 0){
			printf("Arreglo insertado correctamente!!\n");
			
		}
		
	}
	
	mysql_stmt_close(stmt);
	mysql_close(conexion);
}

void listarArreglos() {
    int error_conexion;
    MYSQL *conexion;
    MYSQL_STMT *stmt;
    MYSQL_BIND result[3];
    unsigned long length[3];

    error_conexion = conectar(&conexion);

    if (!error_conexion) {
        stmt = mysql_stmt_init(conexion);

        if (stmt == NULL) {
            printf("No se pudo inicializar statement!!\n");
            return;
        }

        if (mysql_stmt_prepare(stmt, LISTARARREGLOS, strlen(LISTARARREGLOS)) != 0) {
            printf("No se pudo preparar statement: %s\n", mysql_stmt_error(stmt));
            mysql_stmt_close(stmt);
            mysql_close(conexion);
            return;
        }

        if (mysql_stmt_execute(stmt) != 0) {
            printf("No se pudo realizar la consulta: %s\n", mysql_stmt_error(stmt));
            mysql_stmt_close(stmt);
            mysql_close(conexion);
            return;
        }

        memset(result, 0, sizeof(result));

        int idArreglo;
        char tipoFlor[50];
        float precio;

        // Asociar resultados
        result[0].buffer_type = MYSQL_TYPE_LONG;
        result[0].buffer = (void *)&idArreglo;

        result[1].buffer_type = MYSQL_TYPE_STRING;
        result[1].buffer = (void *)tipoFlor;
        result[1].buffer_length = sizeof(tipoFlor);
        result[1].length = &length[1];

        result[2].buffer_type = MYSQL_TYPE_FLOAT;
        result[2].buffer = (void *)&precio;

        if (mysql_stmt_bind_result(stmt, result) != 0) {
            printf("Error al asociar resultados: %s\n", mysql_stmt_error(stmt));
            mysql_stmt_close(stmt);
            mysql_close(conexion);
            return;
        }
		printf(" -----------------------------------------------------------------------------\n");
		printf("|                     Lista de Arreglos Disponibles                           |\n");
		printf(" -----------------------------------------------------------------------------\n");
		printf("|%-15s|", "idArreglo"); printf("%-50s|", "TipoFlor");printf("%-10s|\n", "Precio");
		printf(" -----------------------------------------------------------------------------\n");
		
        while (mysql_stmt_fetch(stmt) == 0) {
            //tipoFlor[length[1]] = '\0'; // asegurar que termine en null
			printf("|%-15d|", idArreglo); printf("%-50s|", tipoFlor); printf("%-10.2f|\n",precio);
			
        }
        
        printf(" -----------------------------------------------------------------------------\n");

        mysql_stmt_close(stmt);
        mysql_close(conexion);
    }
}

void actualizarPrecioArreglo(int idArreglo, float precio){
	int error_conexion;
	
	MYSQL *conexion;
	MYSQL_BIND bind[2];
	MYSQL_STMT *stmt;
	
	error_conexion = conectar(&conexion);
	
	if(!error_conexion){
		stmt = mysql_stmt_init(conexion);
		
		if(stmt == NULL){
			printf("No se pudo inicializar el statement: %s", mysql_stmt_error(stmt));
			return;
		}
		
		if(mysql_stmt_prepare(stmt, ACTUALIZARARREGLO, strlen(ACTUALIZARARREGLO))!= 0){
			printf("No se pudo preparar el statement: %s", mysql_stmt_error(stmt));
			return;
		}
		
		memset(bind, 0, sizeof(bind));
		
		bind[0].buffer_type = MYSQL_TYPE_FLOAT;
		bind[0].buffer = (void*) &precio;
		
		bind[1].buffer_type = MYSQL_TYPE_LONG;
		bind[1].buffer = (void*)&idArreglo;
		
		if(mysql_stmt_bind_param(stmt, bind)!= 0){
			printf("No se pudieron asociar parametros: %s\n", mysql_stmt_error(stmt));
			return;
		}
		
		if(mysql_stmt_execute(stmt) == 0){
			printf("Precio actualizado!\n");
			
		}
		
		mysql_stmt_close(stmt);
		mysql_close(conexion);
		return;
		
	}
}

void eliminarArreglo(int idArreglo){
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
		
		if(mysql_stmt_prepare(stmt,ELIMINARARREGLO,strlen(ELIMINARARREGLO))!= 0){
			printf("Error al inicializar Sentencia: %s", mysql_stmt_error(stmt));
			
			mysql_stmt_close(stmt);
			mysql_close(conexion);
			return FALSE;
		}
		
		//configurando bind
		memset(&bind, 0, sizeof(bind));
		
		//configurando parametro de id
		bind.buffer_type = MYSQL_TYPE_LONG;
		bind.buffer = (void*) &idArreglo;
		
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

void listarPedidos(){
	int error_conexion;
	MYSQL *conexion;
	MYSQL_STMT *stmt;
	MYSQL_BIND result[7];
	unsigned long length[6];
	
	error_conexion = conectar(&conexion);
	
	if(!error_conexion){
		stmt = mysql_stmt_init(conexion);
		
		if(stmt == NULL){
			printf("No se pudo inicializar statement!!\n");
			return;
		}
		
		if(mysql_stmt_prepare(stmt,LISTARPEDIDOS, strlen(LISTARPEDIDOS))!=0){
			printf("no se pudo preparar statement\n");
			return;
		}
		
		
		if(mysql_stmt_execute(stmt)!=0){
			printf("no se pudo realizar la consulta!\n");
			return;
		}
		
		memset(result, 0, sizeof(result));
		
		int idPedido;
		char direccion[250];
		char detalles[250];
		float total;
		char nombre[100];
		char apellido[100];
		char estado[20];
		
		result[0].buffer_type = MYSQL_TYPE_LONG;
		result[0].buffer = (void*) &idPedido;
		
		result[1].buffer_type = MYSQL_TYPE_STRING;
		result[1].buffer = (void*) direccion;
		result[1].buffer_length = sizeof(direccion);
		result[1].length = &length[0];
		
		result[2].buffer_type = MYSQL_TYPE_STRING;
		result[2].buffer = (void*) detalles;
		result[2].buffer_length = sizeof(detalles);
		result[2].length = &length[1];
		
		result[3].buffer_type = MYSQL_TYPE_FLOAT;
		result[3].buffer = (void*) &total;

		result[4].buffer_type = MYSQL_TYPE_STRING;
		result[4].buffer = (void*) estado;
		result[4].buffer_length = sizeof(estado);
		result[4].length = &length[2];
		
		result[5].buffer_type = MYSQL_TYPE_STRING;
		result[5].buffer = (void*) nombre;
		result[5].buffer_length = sizeof(nombre);
		result[5].length = &length[3];
		
		result[6].buffer_type = MYSQL_TYPE_STRING;
		result[6].buffer = (void*) apellido;
		result[6].buffer_length = sizeof(apellido);
		result[6].length = &length[4];
		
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
			return ;
		}
		
		printf("\n--- Todos los Pedidos ---\n");
		while(mysql_stmt_fetch(stmt) == 0){
			printf("------------------------------\n");
			printf("ID Pedido: %d\n", idPedido);
			printf("Direccion: %s\n", direccion);
			printf("Detalles: %s\n", detalles);
			printf("Total: %.2f\n", total);
			printf("Estado: %s\n",estado);
			printf("Nombre: %s\n", nombre);
			printf("Apellido: %s\n", apellido);
			printf("------------------------------\n");
		}
		
		mysql_stmt_close(stmt);
		mysql_close(conexion);
		return;
		
	}
}

void listarPedidosPendientes(){
	
	int error_conexion;
	MYSQL *conexion;
	MYSQL_STMT *stmt;
	MYSQL_BIND result[6];
	unsigned long length[5];
	
	error_conexion = conectar(&conexion);
	
	if(!error_conexion){
		stmt = mysql_stmt_init(conexion);
		
		if(stmt == NULL){
			printf("No se pudo inicializar statement!!\n");
			return;
		}
		
		if(mysql_stmt_prepare(stmt,LISTAPEDIDOPENDIENTE, strlen(LISTAPEDIDOPENDIENTE))!=0){
			printf("no se pudo preparar statement\n");
			return;
		}
		
		
		if(mysql_stmt_execute(stmt)!=0){
			printf("no se pudo realizar la consulta!\n");
			return;
		}
		
		memset(result, 0, sizeof(result));
		
		int idPedido;
		char direccion[250];
		char detalles[250];
		float total;
		char nombre[100];
		char apellido[100];
		
		result[0].buffer_type = MYSQL_TYPE_LONG;
		result[0].buffer = (void*) &idPedido;
		
		result[1].buffer_type = MYSQL_TYPE_STRING;
		result[1].buffer = (void*) direccion;
		result[1].buffer_length = sizeof(direccion);
		result[1].length = &length[0];
		
		result[2].buffer_type = MYSQL_TYPE_STRING;
		result[2].buffer = (void*) detalles;
		result[2].buffer_length = sizeof(detalles);
		result[2].length = &length[1];
		
		result[3].buffer_type = MYSQL_TYPE_FLOAT;
		result[3].buffer = (void*) &total;

		result[4].buffer_type = MYSQL_TYPE_STRING;
		result[4].buffer = (void*) nombre;
		result[4].buffer_length = sizeof(nombre);
		result[4].length = &length[2];
		
		result[5].buffer_type = MYSQL_TYPE_STRING;
		result[5].buffer = (void*) apellido;
		result[5].buffer_length = sizeof(apellido);
		result[5].length = &length[2];
		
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
			return ;
		}
		
		printf("\n--- Pedidos Pendientes ---\n");
		while(mysql_stmt_fetch(stmt) == 0){
			printf("------------------------------\n");
			printf("ID Pedido: %d\n", idPedido);
			printf("Direccion: %s\n", direccion);
			printf("Detalles: %s\n", detalles);
			printf("Total: %.2f\n", total);
			printf("Nombre: %s\n", nombre);
			printf("Apellido: %s\n", apellido);
			printf("------------------------------\n");
		}
		
		mysql_stmt_close(stmt);
		mysql_close(conexion);
		return;
		
	}
}

void marcarPedidoEntregado(int idPedido){
	int error_conexion;
	MYSQL *conexion;
	MYSQL_STMT *stmt;
	MYSQL_BIND bind[2];
	
	unsigned long length;
	
	char entregado[20] = "Entregado";
	
	error_conexion = conectar(&conexion);
	
	if(!error_conexion){
		stmt = mysql_stmt_init(conexion);
		
		if(stmt == NULL){
			printf("No se pudo inicializar el statement!!\n");
			
			return;
		}
		
		if(mysql_stmt_prepare(stmt,ENTREGARPEDIDO, strlen(ENTREGARPEDIDO))==0){
			
			memset(bind, 0, sizeof(bind));
			
			length = strlen(entregado);
			
			bind[0].buffer_type = MYSQL_TYPE_STRING;
			bind[0].buffer = (void *) entregado;
			bind[0].buffer_length = 20;
			bind[0].length = &length;
			
			bind[1].buffer_type = MYSQL_TYPE_LONG;
			bind[1].buffer = (void *)&idPedido;
			
			if(mysql_stmt_bind_param(stmt, bind)!=0){
				printf("no se pudieron asociar parametros!\n");
				
				mysql_stmt_close(stmt);
				mysql_close(conexion);
				return;
			}
			
			if(mysql_stmt_execute(stmt) == 0){
				printf("Marcado como Entregado correctamente!!\n");
				
			}
			
			mysql_stmt_close(stmt);
			mysql_close(conexion);
			return;
			
		}
		
	}

}