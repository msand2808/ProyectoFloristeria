-- ===========================================
-- BASE DE DATOS: FLORISTERIA
-- ===========================================

-- CLIENTES
INSERT INTO CLIENTE (nombre, apellido, telefono) VALUES
('Maryori', 'Salazar', '55443322'),
('Alejandro', 'Salazar', '55667788'),
('Ashly', 'Veliz', '55221144'),
('Luciana', 'Mazariegos', '55336677'),
('Julio', 'Posadas', '55118899'),
('May', 'Gutierrez', '55446699'),
('David', 'Sandoval', '55114422'),
('Angel', 'Jimenez', '55997788');

-- ARREGLOS
INSERT INTO ARREGLO (tipoFlor, precio) VALUES
('Rosas rojas', 120.00),
('Tulipanes amarillos', 200.00),
('Lirios', 180.00),
('Orquídeas moradas', 250.00),
('Girasoles', 90.00),
('Claveles mixtos', 110.00),
('Jazmín', 40.00),
('Margarita', 40.00),
('Hortensias',30.00 ),
('Gerberas', 50),
('Peoneas', 200),
('Gardenias', 70),
('Narciso', 50),
('Iris', 50),
('Calendula', 30),
('Gladiolo', 50),
('Lirio de los Valles', 40),
('Guisante de olor', 100),
('Loto', 70),
('Violetas', 30),
('Impatiens', 100),
('Bugambilia', 50),
('Lirio de cala', 30),
('Ranunculo', 70),
('Milenrama', 30),
('Asiano', 30),
('Azafran', 50),
('Dalia', 50),
('Camelia', 30),
('Flor de pascua', 45); 

-- EMPLEADOS
INSERT INTO EMPLEADO (nombre, apellido, telefono) VALUES
('Emanuel', 'Garcia', '55889900'),
('Alan', 'Ceron', '55775544'),
('Misael', 'Sandoval', '55330011');





-- PEDIDOS (ahora con direccion y detalles)
INSERT INTO PEDIDO (fechaPedido, total, direccion, detalles, idCliente, estado) VALUES
('2025-10-01', 240.00, 'Av. Las Flores 123, Chiquimula', 'Entregado sin novedad', 1, 'Entregado'),
('2025-10-03', 150.00, 'Zona 1, frente al parque central', 'Cliente recogió en tienda', 1, 'Entregado'),
('2025-10-05', 250.00, 'Residenciales La Paz, casa 8', 'Entregado a un familiar', 2, default),
('2025-10-07', 180.00, 'Barrio El Carmen, Chiquimula', 'Cliente no estaba, se reprogramó', 3, 'Entregado'),
('2025-10-08', 90.00, 'Aldea El Ingenio', 'Cliente aún no confirma dirección', 4, 'Entregado'),
('2025-10-09', 200.00, 'Zona 3, frente a colegio X', 'Entregado correctamente', 5, default),
('2025-10-10', 110.00, 'Col. Las Rosas, casa 22', 'Entregado a tiempo', 6, default),
('2025-10-11', 250.00, 'Zona 4, sobre la principal', 'Entregado tarde por lluvia', 7, default),
('2025-10-12', 90.00, 'Zona 2, detrás del mercado', 'Pendiente de entrega', 8, default);

-- ENTREGA (solo control de quién entrega y estado)
INSERT INTO ENTREGA (idEmpleado, idPedido) VALUES
(1, 1),
(2, 2),
(3, 3),
(1, 4),
(2, 5),
(3, 6),
(2, 7),
(1, 8),
(3, 9);

-- PEDIDOARREGLO (detalle de pedidos)
INSERT INTO PEDIDOARREGLO (idPedido, idArreglo, cantArreglos) VALUES
(1, 1, 2), -- Maryori compró 2 arreglos de rosas rojas
(2, 2, 1), -- Maryori segundo pedido: tulipanes
(3, 4, 1), -- Alejandro: orquídeas
(4, 3, 1), -- Ashly: lirios
(5, 5, 1), -- Luciana: girasoles
(6, 1, 1), -- Julio: rosas
(6, 6, 1), -- Julio: claveles
(7, 6, 1), -- May: claveles
(8, 4, 1), -- David: orquídeas
(9, 5, 1); -- Angel: girasoles
-- PAGOS
INSERT INTO PAGO (fechaPago, monto, pagado, idPedido) VALUES
(default, 240.00, 1, 1),  -- Maryori, pedido 1, entregado y pagado
('2025-10-03', 150.00, 1, 2),  -- Maryori, pedido 2
('2025-10-05', 250.00, 0, 3),  -- Alejandro, aún pendiente
('2025-10-07', 180.00, 1, 4),  -- Ashly, pagado
('2025-10-08', 90.00, 1, 5),   -- Luciana, pagado
('2025-10-09', 200.00, 0, 6),  -- Julio, pendiente
('2025-10-10', 110.00, 0, 7),  -- May, pendiente
('2025-10-11', 250.00, 0, 8),  -- David, pendiente
('2025-10-12', 90.00, 0, 9);   -- Angel, pendiente


