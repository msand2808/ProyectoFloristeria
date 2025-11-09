#include"header.h"

int conectar(MYSQL **conexion){
	int error;
	
	*conexion = mysql_init(NULL);
	
	if(mysql_real_connect(*conexion, HOST, USERNAME, PASSWORD, DATABASE, PORT, NULL, 0)!= NULL){
		printf("Conexion Exitosa\n");
		error = FALSE;
	}else{
		printf("Error al conectar a la base de datos: %s\n", mysql_error(*conexion));
		error = TRUE;
	}
	
	return error;
}