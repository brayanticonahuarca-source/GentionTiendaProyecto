const { app, BrowserWindow, ipcMain } = require("electron");
const path = require("path");
const { execFile } = require("child_process");

//==================================================
// EJECUTAR BACKEND C++
//==================================================

function obtenerRutaBackend() {
    if (app.isPackaged) {
        return path.join(
            process.resourcesPath,
            "backend",
            "backend.exe"
        );
    }

    return path.join(__dirname, "..", "backend", "backend.exe");
}

function ejecutarBackend(argumentos) {
    return new Promise((resolve) => {
        const rutaBackend = obtenerRutaBackend();

        execFile(
            rutaBackend,
            argumentos,
            {
                windowsHide: true,
                cwd: app.getPath("userData")
            },
            (error, stdout, stderr) => {
                let salida = stdout.trim();
                let salidaError = stderr.trim();

                if (salida) {
                    resolve(salida);
                    return;
                }

                if (salidaError) {
                    resolve("ERROR|" + salidaError);
                    return;
                }

                if (error) {
                    resolve("ERROR|No se pudo ejecutar el backend C++.");
                    return;
                }

                resolve("ERROR|El backend C++ no devolvio respuesta.");
            }
        );
    });
}

//==================================================
// CONVERTIR PRODUCTO
//==================================================

function convertirProducto(partes) {
    return {
        codigo: Number(partes[2]),
        nombre: partes[3],
        precio: Number(partes[4]),
        stock: Number(partes[5])
    };
}

//==================================================
// CONVERTIR VENTA
//==================================================

function convertirVenta(partes) {
    return {
        id: Number(partes[2]),
        fecha: partes[3],
        hora: partes[4],
        vendedor: partes[5],
        codigoProducto: Number(partes[6]),
        producto: partes[7],
        cantidad: Number(partes[8]),
        precio: Number(partes[9]),
        total: Number(partes[10])
    };
}
function convertirFinanza(partes) {
    return {
        id: Number(partes[2]),
        fecha: partes[3],
        tipo: partes[4],
        descripcion: partes[5],
        monto: Number(partes[6])
    };
}
function convertirReporte(partes) {
    return {
        titulo: partes[2],
        periodo: partes[3],
        cantidadVentas: Number(partes[4]),
        totalVendido: Number(partes[5]),
        totalGastos: Number(partes[6]),
        totalInversiones: Number(partes[7]),
        gananciaNeta: Number(partes[8])
    };
}
function convertirUsuario(partes) {
    return {
        id: Number(partes[2]),
        usuario: partes[3],
        nombreCompleto: partes[4],
        rol: partes[5],
        puedeGestionarUsuarios: partes[6] === "1"
    };
}
// CREAR VENTANA
function crearVentana() {
    const ventana = new BrowserWindow({
        width: 1200,
        height: 800,
        minWidth: 1000,
        minHeight: 650,
        webPreferences: {
            preload: path.join(__dirname, "preload.js"),
            contextIsolation: true,
            nodeIntegration: false
        }
    });

    ventana.loadFile(path.join(__dirname, "..", "web", "index.html"));

}

//==================================================
// PRODUCTOS CON C++
//==================================================

ipcMain.handle("cpp:agregarProducto", async (event, datos) => {
    const salida = await ejecutarBackend([
        "agregar_producto",
        datos.nombre,
        String(datos.precio),
        String(datos.stock)
    ]);

    if (salida.startsWith("ERROR|")) {
        return {
            ok: false,
            mensaje: salida.replace("ERROR|", "")
        };
    }

    const partes = salida.split("|");

    return {
        ok: true,
        producto: convertirProducto(partes)
    };
});

ipcMain.handle("cpp:listarProductos", async () => {
    const salida = await ejecutarBackend(["listar_productos"]);

    if (salida.startsWith("ERROR|")) {
        return {
            ok: false,
            mensaje: salida.replace("ERROR|", ""),
            productos: []
        };
    }

    const partes = salida.split("|");
    const productos = [];

    for (let i = 2; i < partes.length; i++) {
        const datosProducto = partes[i].split("~");

        productos.push({
            codigo: Number(datosProducto[0]),
            nombre: datosProducto[1],
            precio: Number(datosProducto[2]),
            stock: Number(datosProducto[3])
        });
    }

    return {
        ok: true,
        productos: productos
    };
});

ipcMain.handle("cpp:buscarProducto", async (event, codigo) => {
    const salida = await ejecutarBackend([
        "buscar_producto",
        String(codigo)
    ]);

    if (salida.startsWith("ERROR|")) {
        return {
            ok: false,
            mensaje: salida.replace("ERROR|", "")
        };
    }

    const partes = salida.split("|");

    return {
        ok: true,
        producto: convertirProducto(partes)
    };
});

ipcMain.handle("cpp:eliminarProducto", async (event, codigo) => {
    const salida = await ejecutarBackend([
        "eliminar_producto",
        String(codigo)
    ]);

    if (salida.startsWith("ERROR|")) {
        return {
            ok: false,
            mensaje: salida.replace("ERROR|", "")
        };
    }

    return {
        ok: true,
        mensaje: salida.replace("OK|", "")
    };
});

//==================================================
// VENTAS CON C++
//==================================================

ipcMain.handle("cpp:realizarVenta", async (event, datos) => {
    const salida = await ejecutarBackend([
        "realizar_venta",
        String(datos.codigo),
        String(datos.cantidad),
        datos.vendedor
    ]);

    if (salida.startsWith("ERROR|")) {
        return {
            ok: false,
            mensaje: salida.replace("ERROR|", "")
        };
    }

    const partes = salida.split("|");

    return {
        ok: true,
        venta: convertirVenta(partes)
    };
});


ipcMain.handle("cpp:listarVentas", async () => {
    const salida = await ejecutarBackend(["listar_ventas"]);

    if (salida.startsWith("ERROR|")) {
        return {
            ok: false,
            mensaje: salida.replace("ERROR|", ""),
            ventas: []
        };
    }

    const partes = salida.split("|");
    const ventas = [];

    for (let i = 2; i < partes.length; i++) {
        const datosVenta = partes[i].split("~");

        ventas.push({
            id: Number(datosVenta[0]),
            fecha: datosVenta[1],
            hora: datosVenta[2],
            vendedor: datosVenta[3],
            codigoProducto: Number(datosVenta[4]),
            producto: datosVenta[5],
            cantidad: Number(datosVenta[6]),
            precio: Number(datosVenta[7]),
            total: Number(datosVenta[8])
        });
    }

    return {
        ok: true,
        ventas: ventas
    };
});
//==================================================
// FINANZAS CON C++
//==================================================

ipcMain.handle("cpp:registrarGasto", async (event, datos) => {
    const salida = await ejecutarBackend([
        "registrar_gasto",
        datos.descripcion,
        String(datos.monto)
    ]);

    if (salida.startsWith("ERROR|")) {
        return {
            ok: false,
            mensaje: salida.replace("ERROR|", "")
        };
    }

    const partes = salida.split("|");

    return {
        ok: true,
        movimiento: convertirFinanza(partes)
    };
});

ipcMain.handle("cpp:registrarInversion", async (event, datos) => {
    const salida = await ejecutarBackend([
        "registrar_inversion",
        datos.descripcion,
        String(datos.monto)
    ]);

    if (salida.startsWith("ERROR|")) {
        return {
            ok: false,
            mensaje: salida.replace("ERROR|", "")
        };
    }

    const partes = salida.split("|");

    return {
        ok: true,
        movimiento: convertirFinanza(partes)
    };
});

ipcMain.handle("cpp:listarFinanzas", async () => {
    const salida = await ejecutarBackend(["listar_finanzas"]);

    if (salida.startsWith("ERROR|")) {
        return {
            ok: false,
            mensaje: salida.replace("ERROR|", ""),
            movimientos: []
        };
    }

    const partes = salida.split("|");
    const movimientos = [];

    for (let i = 2; i < partes.length; i++) {
        const datosMovimiento = partes[i].split("~");

        movimientos.push({
            id: Number(datosMovimiento[0]),
            fecha: datosMovimiento[1],
            tipo: datosMovimiento[2],
            descripcion: datosMovimiento[3],
            monto: Number(datosMovimiento[4])
        });
    }

    return {
        ok: true,
        movimientos: movimientos
    };
});
//==================================================
// REPORTES CON C++
//==================================================

ipcMain.handle("cpp:generarReporteDiario", async (event, fecha) => {
    const salida = await ejecutarBackend([
        "generar_reporte_diario",
        fecha
    ]);

    if (salida.startsWith("ERROR|")) {
        return {
            ok: false,
            mensaje: salida.replace("ERROR|", "")
        };
    }

    const partes = salida.split("|");

    return {
        ok: true,
        reporte: convertirReporte(partes)
    };
});

ipcMain.handle("cpp:generarReporteMensual", async (event, mes) => {
    const salida = await ejecutarBackend([
        "generar_reporte_mensual",
        mes
    ]);

    if (salida.startsWith("ERROR|")) {
        return {
            ok: false,
            mensaje: salida.replace("ERROR|", "")
        };
    }

    const partes = salida.split("|");

    return {
        ok: true,
        reporte: convertirReporte(partes)
    };
});
//==================================================
// USUARIOS / LOGIN CON C++
//==================================================

ipcMain.handle("cpp:iniciarSesion", async (event, datos) => {
    const salida = await ejecutarBackend([
        "iniciar_sesion",
        datos.usuario,
        datos.clave
    ]);

    if (salida.startsWith("ERROR|")) {
        return {
            ok: false,
            mensaje: salida.replace("ERROR|", "")
        };
    }

    const partes = salida.split("|");

    return {
        ok: true,
        usuario: convertirUsuario(partes)
    };
});
//==================================================
// EVENTOS ELECTRON
//==================================================

app.whenReady().then(() => {
    crearVentana();

    app.on("activate", () => {
        if (BrowserWindow.getAllWindows().length === 0) {
            crearVentana();
        }
    });
});

app.on("window-all-closed", () => {
    if (process.platform !== "darwin") {
        app.quit();
    }
});