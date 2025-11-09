#include"header.h"
#define INSERTARPAGO "insert into pago (idPedido, monto) values (?,?)"
#define SELECTPAGO "select pag.idPedido, p.fechaPedido, pag.fechaPago, pag.monto, pag.pagado, c.nombre, c.apellido from pago pag inner join Pedido p on p.idPedido = pag.idPedido inner join Cliente c on c.idCliente = p.idCliente where pag.pagado = ?;"
#define UPDATEPAGO "update pago set pagado = 1, fechaPago = current_date() where idPedido = ?;"
void insertarPago(int idPedido, float precio){
	int error_conexion;
	
	MYSQL *conexion;
	MYSQL_BIND bind[2];
	MYSQL_STMT *stmt;
	
	error_conexion = conectar(&conexion);
	
	if(!error_conexion){
		stmt = mysql_stmt_init(conexion);
		
		
		if(mysql_stmt_prepare(stmt, INSERTARPAGO, strlen(INSERTARPAGO))!=0){
			printf("No se pudo preparar el statement!!\n");
			
			return;
		}
		
		memset(bind, 0, sizeof(bind));
		
		bind[0].buffer_type = MYSQL_TYPE_LONG;
		bind[0].buffer = (void*) &idPedido;
		
		bind[1].buffer_type = MYSQL_TYPE_FLOAT;
		bind[1].buffer = (void*) &precio;
		
		if(mysql_stmt_bind_param(stmt, bind)!=0){
			printf("No  se pudieron asociar los parametros!!\n");
			
			return;
		}
		
		if(mysql_stmt_execute(stmt) == 0){
			printf("Pago agregado con exito!!");
		
		}
		
		mysql_stmt_close(stmt);
		mysql_close(conexion);
		
		
	}
	
}

short listarPagosParam(short filtroPagado) {
    int error_conexion;
    MYSQL *conexion;
    MYSQL_STMT *stmt;
    MYSQL_BIND result[7];
    MYSQL_BIND bind[1];
    unsigned long length[7];


    error_conexion = conectar(&conexion);
    if (error_conexion) {
        printf("Error de conexión a la base de datos\n");
        return FALSE;
    }

    stmt = mysql_stmt_init(conexion);
    if (stmt == NULL) {
        printf("No se pudo inicializar el statement\n");
        mysql_close(conexion);
        return FALSE;
    }

    if (mysql_stmt_prepare(stmt, SELECTPAGO, strlen(SELECTPAGO)) != 0) {
        printf("Error al preparar: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        mysql_close(conexion);
        return FALSE;
    }

    memset(bind, 0, sizeof(bind));
    bind[0].buffer_type = MYSQL_TYPE_SHORT;
    bind[0].buffer = (void*)&filtroPagado;

    if (mysql_stmt_bind_param(stmt, bind) != 0) {
        printf("No se pudieron asociar los parámetros: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        mysql_close(conexion);
        return FALSE;
    }

    if (mysql_stmt_execute(stmt) != 0) {
        printf("Error al ejecutar: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        mysql_close(conexion);
        return FALSE;
    }

    memset(result, 0, sizeof(result));

    // Variables que reciben datos
    int idPago;
    char fechaPedido[100], fechaPago[100], nombre[100], apellido[100];
    short estadoPagado;
    float monto;

    // Asignación de resultados
    result[0].buffer_type = MYSQL_TYPE_LONG;
    result[0].buffer = (void*)&idPago;

    result[1].buffer_type = MYSQL_TYPE_STRING;
    result[1].buffer = (void*)fechaPedido;
    result[1].buffer_length = sizeof(fechaPedido);
    result[1].length = &length[0];

    result[2].buffer_type = MYSQL_TYPE_STRING;
    result[2].buffer = (void*)fechaPago;
    result[2].buffer_length = sizeof(fechaPago);
    result[2].length = &length[1];

    result[3].buffer_type = MYSQL_TYPE_FLOAT;
    result[3].buffer = (void*)&monto;

    result[4].buffer_type = MYSQL_TYPE_SHORT;
    result[4].buffer = (void*)&estadoPagado;

    result[5].buffer_type = MYSQL_TYPE_STRING;
    result[5].buffer = (void*)nombre;
    result[5].buffer_length = sizeof(nombre);
    result[5].length = &length[3];

    result[6].buffer_type = MYSQL_TYPE_STRING;
    result[6].buffer = (void*)apellido;
    result[6].buffer_length = sizeof(apellido);
    result[6].length = &length[4];

    if (mysql_stmt_bind_result(stmt, result) != 0) {
        printf("Error al asociar resultados: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        mysql_close(conexion);
        return FALSE;
    }

    if (mysql_stmt_store_result(stmt) != 0) {
        printf("Error al almacenar resultados: %s\n", mysql_stmt_error(stmt));
        mysql_stmt_close(stmt);
        mysql_close(conexion);
        return FALSE;
    }

    printf("\n--- RESULTADOS DE PAGOS ---\n");
    while (mysql_stmt_fetch(stmt) == 0) {
        printf("ID Pedido: %d\n", idPago);
        printf("Fecha Pedido: %s\n", fechaPedido);
        printf("Fecha Pago: %s\n", fechaPago);
        printf("Monto: %.2f\n", monto);
        printf("Pagado: %d\n", estadoPagado);
        printf("Cliente: %s %s\n", nombre, apellido);
        printf("----------------------------\n");
    }

    mysql_stmt_free_result(stmt);
    mysql_stmt_close(stmt);
    mysql_close(conexion);
    return TRUE;
}

void updatePago(int idPedido){
	int error_conexion;
	MYSQL *conexion;
	MYSQL_STMT *stmt;
	MYSQL_BIND bind[1];
	
	error_conexion = conectar(&conexion);
	
	if(!error_conexion){
		stmt = mysql_stmt_init(conexion);
		
		if(stmt == NULL){
			printf("No se pudo inicializar el statement!!\n");
			
			mysql_close(conexion);
			return;
		}
		
		if(mysql_stmt_prepare(stmt,UPDATEPAGO, strlen(UPDATEPAGO))!=0){
			printf("No se pudo preparar el statement!\n");
			
			mysql_stmt_close(stmt);
			mysql_close(conexion);
			
			return;
			
		}	
		memset(bind, 0, sizeof(bind));
		
		bind[0].buffer_type = MYSQL_TYPE_LONG;
		bind[0].buffer = (void *) &idPedido;
		
		if(mysql_stmt_bind_param(stmt, bind)!= 0){
			printf("No se pudieron asociar parametros\n");
			
			mysql_stmt_close(stmt);
			mysql_close(conexion);
			
			return;
		}
		
		if(mysql_stmt_execute(stmt) == 0){
			printf("Pago recibido!!\n");
			
		}
		
	}
	
			mysql_stmt_close(stmt);
			mysql_close(conexion);
			
			return;
	
}