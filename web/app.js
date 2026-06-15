let productos = [];
let ventas = [];
let gastos = [];
let inversiones = [];

let usuarioActual = null;
let temporizadorMensaje = null;

//==================================================
// MENSAJES VISUALES
//==================================================

function mostrarError(mensaje) {
    let caja = document.getElementById("mensajeGlobal");

    if (!caja) {
        return;
    }

    caja.textContent = mensaje;
    caja.classList.remove("oculta");
    caja.classList.remove("exito");

    if (temporizadorMensaje) {
        clearTimeout(temporizadorMensaje);
    }

    temporizadorMensaje = setTimeout(() => {
        caja.classList.add("oculta");
    }, 3000);
}

function mostrarExito(mensaje) {
    let caja = document.getElementById("mensajeGlobal");

    if (!caja) {
        return;
    }

    caja.textContent = mensaje;
    caja.classList.remove("oculta");
    caja.classList.add("exito");

    if (temporizadorMensaje) {
        clearTimeout(temporizadorMensaje);
    }

    temporizadorMensaje = setTimeout(() => {
        caja.classList.add("oculta");
    }, 3000);
}

function establecerTexto(id, texto) {
    let elemento = document.getElementById(id);

    if (elemento) {
        elemento.textContent = texto;
    }
}

//==================================================
// UTILIDADES VISUALES
//==================================================

function obtenerFechaActual() {
    let fecha = new Date();

    let anio = fecha.getFullYear();
    let mes = String(fecha.getMonth() + 1).padStart(2, "0");
    let dia = String(fecha.getDate()).padStart(2, "0");

    return `${anio}-${mes}-${dia}`;
}

function obtenerMesActual() {
    let fecha = new Date();

    let anio = fecha.getFullYear();
    let mes = String(fecha.getMonth() + 1).padStart(2, "0");

    return `${anio}-${mes}`;
}

function esAdministrador() {
    return usuarioActual && usuarioActual.rol === "ADMINISTRADOR";
}

//==================================================
// LOGIN CON C++
//==================================================

async function iniciarSesion() {
    let usuario = document.getElementById("usuarioLogin").value;
    let clave = document.getElementById("claveLogin").value;

    let respuesta = await window.cpp.iniciarSesion({
        usuario: usuario,
        clave: clave
    });

    if (!respuesta.ok) {
        mostrarError(respuesta.mensaje);
        return;
    }

    usuarioActual = respuesta.usuario;

    document.getElementById("login").classList.add("oculta");
    document.getElementById("appPrincipal").classList.remove("oculta");

    establecerTexto(
        "usuarioActualTexto",
        usuarioActual.nombreCompleto + " - " + usuarioActual.rol
    );

    await cargarProductosDesdeCpp();
    await cargarVentasDesdeCpp();
    await cargarFinanzasDesdeCpp();

    await mostrarVista("dashboard");

    mostrarExito("Sesión iniciada correctamente desde C++.");
}

function cerrarSesion() {
    usuarioActual = null;

    document.getElementById("usuarioLogin").value = "";
    document.getElementById("claveLogin").value = "";

    document.getElementById("appPrincipal").classList.add("oculta");
    document.getElementById("login").classList.remove("oculta");

    productos = [];
    ventas = [];
    gastos = [];
    inversiones = [];

    mostrarExito("Sesión cerrada.");
}

//==================================================
// NAVEGACION
//==================================================

async function mostrarVista(id) {
    if (!usuarioActual) {
        mostrarError("Primero debe iniciar sesión.");
        return;
    }

    if (id === "finanzas" && !esAdministrador()) {
        mostrarError("No tiene permisos para acceder a Finanzas.");
        return;
    }

    if (id === "reportes" && !esAdministrador()) {
        mostrarError("No tiene permisos para acceder a Reportes.");
        return;
    }

    let vistas = document.querySelectorAll(".vista");

    vistas.forEach(vista => {
        vista.classList.remove("activa");
    });

    let vistaActual = document.getElementById(id);

    if (vistaActual) {
        vistaActual.classList.add("activa");
    }

    await actualizarPantalla();
}

//==================================================
// PRODUCTOS CON C++
//==================================================

async function agregarProducto() {
    let nombre = document.getElementById("nombreProducto").value;
    let precio = document.getElementById("precioProducto").value;
    let stock = document.getElementById("stockProducto").value;

    let respuesta = await window.cpp.agregarProducto({
        nombre: nombre,
        precio: precio,
        stock: stock
    });

    if (!respuesta.ok) {
        mostrarError(respuesta.mensaje);
        return;
    }

    document.getElementById("nombreProducto").value = "";
    document.getElementById("precioProducto").value = "";
    document.getElementById("stockProducto").value = "";

    mostrarExito("Producto agregado correctamente.");

    await cargarProductosDesdeCpp();
}

async function cargarProductosDesdeCpp() {
    let respuesta = await window.cpp.listarProductos();

    if (!respuesta.ok) {
        mostrarError(respuesta.mensaje);
        return;
    }

    productos = respuesta.productos;

    actualizarProductos();
    await actualizarDashboard();
    await actualizarReportes();
}

async function eliminarProducto(codigo) {
    let respuesta = await window.cpp.eliminarProducto(codigo);

    if (!respuesta.ok) {
        mostrarError(respuesta.mensaje);
        return;
    }

    mostrarExito(respuesta.mensaje);

    await cargarProductosDesdeCpp();
}

//==================================================
// VENTAS CON C++
//==================================================

async function realizarVenta() {
    let codigo = document.getElementById("productoVenta").value;
    let cantidad = document.getElementById("cantidadVenta").value;

    let vendedor = "Vendedor";

    if (usuarioActual && usuarioActual.nombreCompleto) {
        vendedor = usuarioActual.nombreCompleto;
    }

    let respuesta = await window.cpp.realizarVenta({
        codigo: codigo,
        cantidad: cantidad,
        vendedor: vendedor
    });

    if (!respuesta.ok) {
        mostrarError(respuesta.mensaje);
        return;
    }

    document.getElementById("cantidadVenta").value = "";

    mostrarExito("Venta registrada correctamente desde C++.");

    await cargarProductosDesdeCpp();
    await cargarVentasDesdeCpp();
}

async function cargarVentasDesdeCpp() {
    let respuesta = await window.cpp.listarVentas();

    if (!respuesta.ok) {
        mostrarError(respuesta.mensaje);
        return;
    }

    ventas = respuesta.ventas;

    actualizarVentas();
    await actualizarDashboard();
    await actualizarReportes();
}

//==================================================
// FINANZAS CON C++
//==================================================

async function registrarGasto() {
    let descripcion = document.getElementById("descripcionGasto").value;
    let monto = document.getElementById("montoGasto").value;

    let respuesta = await window.cpp.registrarGasto({
        descripcion: descripcion,
        monto: monto
    });

    if (!respuesta.ok) {
        mostrarError(respuesta.mensaje);
        return;
    }

    document.getElementById("descripcionGasto").value = "";
    document.getElementById("montoGasto").value = "";

    mostrarExito("Gasto registrado correctamente desde C++.");

    await cargarFinanzasDesdeCpp();
}

async function registrarInversion() {
    let descripcion = document.getElementById("descripcionInversion").value;
    let monto = document.getElementById("montoInversion").value;

    let respuesta = await window.cpp.registrarInversion({
        descripcion: descripcion,
        monto: monto
    });

    if (!respuesta.ok) {
        mostrarError(respuesta.mensaje);
        return;
    }

    document.getElementById("descripcionInversion").value = "";
    document.getElementById("montoInversion").value = "";

    mostrarExito("Inversión registrada correctamente desde C++.");

    await cargarFinanzasDesdeCpp();
}

async function cargarFinanzasDesdeCpp() {
    let respuesta = await window.cpp.listarFinanzas();

    if (!respuesta.ok) {
        mostrarError(respuesta.mensaje);
        return;
    }

    gastos = respuesta.movimientos.filter(movimiento =>
        movimiento.tipo === "GASTO"
    );

    inversiones = respuesta.movimientos.filter(movimiento =>
        movimiento.tipo === "INVERSION"
    );

    actualizarFinanzas();
    await actualizarDashboard();
    await actualizarReportes();
}

//==================================================
// ACTUALIZACION GENERAL
//==================================================

async function actualizarPantalla() {
    actualizarProductos();
    actualizarVentas();
    actualizarFinanzas();
    await actualizarDashboard();
    await actualizarReportes();
}

//==================================================
// TABLA PRODUCTOS
//==================================================

function actualizarProductos() {
    let tabla = document.getElementById("tablaProductos");
    let select = document.getElementById("productoVenta");

    if (!tabla || !select) {
        return;
    }

    tabla.innerHTML = "";
    select.innerHTML = "";

    productos.forEach(producto => {
        tabla.innerHTML += `
            <tr>
                <td>${producto.codigo}</td>
                <td>${producto.nombre}</td>
                <td>S/ ${producto.precio.toFixed(2)}</td>
                <td>${producto.stock}</td>
                <td>
                    <button onclick="eliminarProducto(${producto.codigo})">
                        Eliminar
                    </button>
                </td>
            </tr>
        `;

        select.innerHTML += `
            <option value="${producto.codigo}">
                ${producto.codigo} - ${producto.nombre} - Stock: ${producto.stock}
            </option>
        `;
    });
}

//==================================================
// TABLA VENTAS
//==================================================

function actualizarVentas() {
    let tabla = document.getElementById("tablaVentas");

    if (!tabla) {
        return;
    }

    tabla.innerHTML = "";

    ventas.forEach(venta => {
        tabla.innerHTML += `
            <tr>
                <td>${venta.id}</td>
                <td>${venta.producto}</td>
                <td>${venta.cantidad}</td>
                <td>S/ ${venta.total.toFixed(2)}</td>
            </tr>
        `;
    });
}

//==================================================
// TABLA FINANZAS
//==================================================

function actualizarFinanzas() {
    let tabla = document.getElementById("tablaFinanzas");

    if (!tabla) {
        return;
    }

    tabla.innerHTML = "";

    gastos.forEach(gasto => {
        tabla.innerHTML += `
            <tr>
                <td>${gasto.fecha}</td>
                <td>${gasto.tipo}</td>
                <td>${gasto.descripcion}</td>
                <td>S/ ${gasto.monto.toFixed(2)}</td>
            </tr>
        `;
    });

    inversiones.forEach(inversion => {
        tabla.innerHTML += `
            <tr>
                <td>${inversion.fecha}</td>
                <td>${inversion.tipo}</td>
                <td>${inversion.descripcion}</td>
                <td>S/ ${inversion.monto.toFixed(2)}</td>
            </tr>
        `;
    });
}

//==================================================
// DASHBOARD CON C++
//==================================================

async function actualizarDashboard() {
    let fechaActual = obtenerFechaActual();

    let respuesta = await window.cpp.generarReporteDiario(fechaActual);

    if (!respuesta.ok) {
        mostrarError(respuesta.mensaje);
        return;
    }

    let reporte = respuesta.reporte;

    establecerTexto("totalVendido", "S/ " + reporte.totalVendido.toFixed(2));
    establecerTexto("cantidadProductos", productos.length);
    establecerTexto("cantidadVentas", reporte.cantidadVentas);
    establecerTexto("gananciaNeta", "S/ " + reporte.gananciaNeta.toFixed(2));
    establecerTexto("totalGastos", "S/ " + reporte.totalGastos.toFixed(2));
    establecerTexto("totalInversiones", "S/ " + reporte.totalInversiones.toFixed(2));
}

//==================================================
// REPORTES CON C++
//==================================================

async function actualizarReportes() {
    let fechaActual = obtenerFechaActual();

    let respuesta = await window.cpp.generarReporteDiario(fechaActual);

    if (!respuesta.ok) {
        mostrarError(respuesta.mensaje);
        return;
    }

    let reporte = respuesta.reporte;

    establecerTexto("reporteVendido", "S/ " + reporte.totalVendido.toFixed(2));
    establecerTexto("reporteGastos", "S/ " + reporte.totalGastos.toFixed(2));
    establecerTexto("reporteInversiones", "S/ " + reporte.totalInversiones.toFixed(2));
    establecerTexto("reporteGanancia", "S/ " + reporte.gananciaNeta.toFixed(2));
}

//==================================================
// REPORTE MENSUAL OPCIONAL
//==================================================

async function actualizarReporteMensual() {
    let mesActual = obtenerMesActual();

    let respuesta = await window.cpp.generarReporteMensual(mesActual);

    if (!respuesta.ok) {
        mostrarError(respuesta.mensaje);
        return;
    }

    let reporte = respuesta.reporte;

    establecerTexto("reporteVendido", "S/ " + reporte.totalVendido.toFixed(2));
    establecerTexto("reporteGastos", "S/ " + reporte.totalGastos.toFixed(2));
    establecerTexto("reporteInversiones", "S/ " + reporte.totalInversiones.toFixed(2));
    establecerTexto("reporteGanancia", "S/ " + reporte.gananciaNeta.toFixed(2));
}

//==================================================
// INICIO DE LA APP
//==================================================

async function iniciarAplicacion() {
    document.getElementById("appPrincipal").classList.add("oculta");
    document.getElementById("login").classList.remove("oculta");
}

iniciarAplicacion();