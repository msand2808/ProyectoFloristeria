select c.idCliente, c.nombre, c.apellido, c.telefono,a.tipoFlor, p.fechaPedido, p.total, pag.pagado from Cliente c
inner join Pedido p on p.idCliente = c.idCliente
inner join PedidoArreglo pa on pa.idPedido = p.idPedido
inner join Arreglo a on a.idArreglo = pa.idArreglo
inner join Pago pag on pag.idPedido = p.idPedido
order by c.idCliente;

select * from arreglo;

update Arreglo set precio = 110
where idArreglo = 2;

select * from cliente;


delete from cliente 
where idCliente = 9;
select precio from arreglo where idArreglo = 1;
select * from pedido;
select * from pedidoarreglo;

select p.idPedido, p.direccion, p.detalles, p.total,p.estado, em.nombre, em.apellido from pedido p
inner join entrega e on e.idPedido = p.idPedido
inner join empleado em on e.idEmpleado = em.idEmpleado
where em.idEmpleado = 1 and p.estado = 'Entregado';

delete from pedidoarreglo where idPedido = 1;
delete from pedidoarreglo where idPedido = 2;
delete from entrega where idPedido = 1;
delete from entrega where idPedido = 2;
delete from Pedido where idCliente = 1;
delete from cliente where idCliente = 1;
select * from empleado;
select * from entrega;

select * from pedido;
select * from arreglo;
select * from pago;
select p.idPedido, p.direccion, p.detalles, p.total, c.nombre, c.apellido, p.estado, pag.pagado from Pedido p
inner join Cliente c on c.idCliente = p.idCliente
inner join Pago pag on p.idPedido = pag.idPedido;

select p.idPedido, p.direccion, p.detalles, p.total,p.estado, c.nombre, c.apellido from pedido p inner join Cliente c on c.idCliente = p.idCliente;
select pag.idPago, p.fechaPedido, pag.monto, pag.pagado  from pago pag inner join Pedido p on p.idPedido = pag.idPedido;