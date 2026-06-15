const { contextBridge, ipcRenderer } = require("electron");

contextBridge.exposeInMainWorld("cpp", {
    agregarProducto: (datos) => ipcRenderer.invoke("cpp:agregarProducto", datos),
    listarProductos: () => ipcRenderer.invoke("cpp:listarProductos"),
    buscarProducto: (codigo) => ipcRenderer.invoke("cpp:buscarProducto", codigo),
    eliminarProducto: (codigo) => ipcRenderer.invoke("cpp:eliminarProducto", codigo),

    realizarVenta: (datos) => ipcRenderer.invoke("cpp:realizarVenta", datos),
    listarVentas: () => ipcRenderer.invoke("cpp:listarVentas"),

    registrarGasto: (datos) => ipcRenderer.invoke("cpp:registrarGasto", datos),
    registrarInversion: (datos) => ipcRenderer.invoke("cpp:registrarInversion", datos),
    listarFinanzas: () => ipcRenderer.invoke("cpp:listarFinanzas"),

    generarReporteDiario: (fecha) => ipcRenderer.invoke("cpp:generarReporteDiario", fecha),
    generarReporteMensual: (mes) => ipcRenderer.invoke("cpp:generarReporteMensual", mes),

    iniciarSesion: (datos) => ipcRenderer.invoke("cpp:iniciarSesion", datos)
});