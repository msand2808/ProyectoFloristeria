drop database if exists floristeria;
create database floristeria;
use floristeria;

create table CLIENTE(
	idCliente int primary key not null auto_increment,
    nombre varchar(100) not null,
    apellido varchar(100) not null,
    telefono varchar(10) not null
);

create table PEDIDO(
	idPedido int primary key not null auto_increment,
    fechaPedido date not null default (current_date()),
    total float default(0),
    direccion varchar(250) not null,
    detalles varchar(250),
    estado varchar(20) default('Pendiente'),
    idCliente int,
    -- atendido bool default(0),
    foreign key(idCliente) references CLIENTE(idCliente)
    on delete set null
);

create table ARREGLO(
	idArreglo int primary key not null auto_increment,
    tipoFlor varchar(50),
    precio float
);

create table PEDIDOARREGLO(
	idPedido int auto_increment not null,
    idArreglo int ,
    cantArreglos int not null,
    foreign key(idPedido) references PEDIDO(idPedido),
    foreign key(idArreglo) references ARREGLO(idArreglo)
    on delete set null
);

create table PAGO(
	idPago int primary key not null auto_increment,
    fechaPago date default null,
    monto float not null,
    pagado bool default(0),
    idPedido int not null,
    foreign key(idPedido) references PEDIDO(idPedido)
    
);
create table EMPLEADO(
	idEmpleado int primary key not null auto_increment,
    nombre varchar(100),
    apellido varchar(100),
    telefono varchar(10)
);

create table ENTREGA(
	idEntrega int primary key not null auto_increment,
    idEmpleado int not null,
    idPedido int not null , 
    foreign key(idPedido) references Pedido(idPedido),
    foreign key(idEmpleado) references Empleado(idEmpleado)
    -- ,
	-- estado varchar(20) default('Pendiente')
);
