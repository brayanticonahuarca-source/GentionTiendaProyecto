#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <iomanip>

#include "../include/BaseDatos.h"
#include "../include/Inventario.h"
#include "../include/Producto.h"
#include "../include/Venta.h"
#include "../include/Finanzas.h"
#include "../include/Excepciones.h"
#include "../include/Reportes.h"
#include "../include/Usuario.h"

using namespace std;

const string RUTA_BASE_DATOS = "datos_cpp.txt";
//==================================================
// CONVERSIONES
//==================================================

int convertirEntero(const string& texto)
{
    try
    {
        size_t posicion = 0;
        int valor = stoi(texto, &posicion);

        if (posicion != texto.size())
        {
            throw EntradaInvalidaException("El valor debe ser un numero entero.");
        }

        return valor;
    }
    catch (...)
    {
        throw EntradaInvalidaException("El valor debe ser un numero entero.");
    }
}

double convertirDouble(const string& texto)
{
    try
    {
        size_t posicion = 0;
        double valor = stod(texto, &posicion);

        if (posicion != texto.size())
        {
            throw EntradaInvalidaException("El valor debe ser un numero decimal valido.");
        }

        return valor;
    }
    catch (...)
    {
        throw EntradaInvalidaException("El valor debe ser un numero decimal valido.");
    }
}

vector<string> dividir(const string& texto, char separador)
{
    vector<string> partes;
    string parte;
    stringstream ss(texto);

    while (getline(ss, parte, separador))
    {
        partes.push_back(parte);
    }

    return partes;
}

string convertirPrecioTexto(double precio)
{
    stringstream ss;
    ss << fixed << setprecision(2) << precio;
    return ss.str();
}

string limpiarSeparadores(const string& texto)
{
    string limpio = texto;

    for (char& caracter : limpio)
    {
        if (caracter == '|' || caracter == '~')
        {
            caracter = ' ';
        }
    }

    return limpio;
}

//==================================================
// LINEAS POR TIPO
//==================================================

vector<string> obtenerLineasPorTipo(BaseDatos& baseDatos, const string& tipo)
{
    vector<string> lineas = baseDatos.leerLineas();
    vector<string> resultado;

    for (const string& linea : lineas)
    {
        vector<string> partes = dividir(linea, '|');

        if (!partes.empty() && partes[0] == tipo)
        {
            resultado.push_back(linea);
        }
    }

    return resultado;
}

//==================================================
// INVENTARIO
// Formato:
// PRODUCTO|codigo|nombre|precio|stock
//==================================================

void cargarInventario(BaseDatos& baseDatos, Inventario& inventario)
{
    vector<string> lineas = baseDatos.leerLineas();

    inventario.limpiar();

    for (const string& linea : lineas)
    {
        vector<string> partes = dividir(linea, '|');

        if (partes.size() == 5 && partes[0] == "PRODUCTO")
        {
            int codigo = convertirEntero(partes[1]);
            string nombre = partes[2];
            double precio = convertirDouble(partes[3]);
            int stock = convertirEntero(partes[4]);

            inventario.cargarProducto(codigo, nombre, precio, stock);
        }
    }
}

vector<string> convertirInventarioALineas(const Inventario& inventario)
{
    vector<string> lineas;
    vector<Producto> productos = inventario.obtenerProductos();

    for (const Producto& producto : productos)
    {
        string linea =
            "PRODUCTO|" +
            to_string(producto.obtenerCodigo()) + "|" +
            limpiarSeparadores(producto.obtenerNombre()) + "|" +
            convertirPrecioTexto(producto.obtenerPrecio()) + "|" +
            to_string(producto.obtenerStock());

        lineas.push_back(linea);
    }

    return lineas;
}

// Guarda productos, ventas y finanzas sin borrar lo demás.
void guardarDatosSistema(
    BaseDatos& baseDatos,
    const Inventario& inventario,
    const vector<string>& ventas,
    const vector<string>& finanzas
)
{
    vector<string> lineas = convertirInventarioALineas(inventario);

    for (const string& venta : ventas)
    {
        lineas.push_back(venta);
    }

    for (const string& movimiento : finanzas)
    {
        lineas.push_back(movimiento);
    }

    baseDatos.sobrescribirLineas(lineas);
}

//==================================================
// IMPRIMIR PRODUCTOS
//==================================================

void imprimirProducto(const Producto& producto)
{
    cout << "OK|PRODUCTO|"
         << producto.obtenerCodigo() << "|"
         << producto.obtenerNombre() << "|"
         << fixed << setprecision(2) << producto.obtenerPrecio() << "|"
         << producto.obtenerStock()
         << endl;
}

void imprimirListaProductos(const Inventario& inventario)
{
    vector<Producto> productos = inventario.obtenerProductos();

    cout << "OK|PRODUCTOS";

    for (const Producto& producto : productos)
    {
        cout << "|"
             << producto.obtenerCodigo() << "~"
             << producto.obtenerNombre() << "~"
             << fixed << setprecision(2) << producto.obtenerPrecio() << "~"
             << producto.obtenerStock();
    }

    cout << endl;
}

//==================================================
// VENTAS
// Formato:
// VENTA|id|fecha|hora|vendedor|codigo|producto|cantidad|precio|total
//==================================================

int calcularSiguienteIdVenta(const vector<string>& ventas)
{
    int mayorId = 0;

    for (const string& linea : ventas)
    {
        vector<string> partes = dividir(linea, '|');

        if (partes.size() >= 2)
        {
            int id = convertirEntero(partes[1]);

            if (id > mayorId)
            {
                mayorId = id;
            }
        }
    }

    return mayorId + 1;
}

void imprimirVenta(
    int id,
    const string& fecha,
    const string& hora,
    const string& vendedor,
    int codigoProducto,
    const string& nombreProducto,
    int cantidad,
    double precioUnitario,
    double total
)
{
    cout << "OK|VENTA|"
         << id << "|"
         << fecha << "|"
         << hora << "|"
         << vendedor << "|"
         << codigoProducto << "|"
         << nombreProducto << "|"
         << cantidad << "|"
         << fixed << setprecision(2) << precioUnitario << "|"
         << fixed << setprecision(2) << total
         << endl;
}

void imprimirListaVentas(const vector<string>& ventas)
{
    cout << "OK|VENTAS";

    for (const string& linea : ventas)
    {
        vector<string> partes = dividir(linea, '|');

        if (partes.size() == 10 && partes[0] == "VENTA")
        {
            cout << "|"
                 << partes[1] << "~"
                 << partes[2] << "~"
                 << partes[3] << "~"
                 << partes[4] << "~"
                 << partes[5] << "~"
                 << partes[6] << "~"
                 << partes[7] << "~"
                 << partes[8] << "~"
                 << partes[9];
        }
    }

    cout << endl;
}

//==================================================
// FINANZAS
// Formato:
// FINANZA|id|fecha|tipo|descripcion|monto
//==================================================

int calcularSiguienteIdFinanza(const vector<string>& finanzas)
{
    int mayorId = 0;

    for (const string& linea : finanzas)
    {
        vector<string> partes = dividir(linea, '|');

        if (partes.size() >= 2)
        {
            int id = convertirEntero(partes[1]);

            if (id > mayorId)
            {
                mayorId = id;
            }
        }
    }

    return mayorId + 1;
}

void imprimirMovimientoFinanciero(
    int id,
    const string& fecha,
    const string& tipo,
    const string& descripcion,
    double monto
)
{
    cout << "OK|FINANZA|"
         << id << "|"
         << fecha << "|"
         << tipo << "|"
         << descripcion << "|"
         << fixed << setprecision(2) << monto
         << endl;
}

void imprimirListaFinanzas(const vector<string>& finanzas)
{
    cout << "OK|FINANZAS";

    for (const string& linea : finanzas)
    {
        vector<string> partes = dividir(linea, '|');

        if (partes.size() == 6 && partes[0] == "FINANZA")
        {
            cout << "|"
                 << partes[1] << "~"
                 << partes[2] << "~"
                 << partes[3] << "~"
                 << partes[4] << "~"
                 << partes[5];
        }
    }

    cout << endl;
}

//==================================================
// COMANDOS PRODUCTOS
//==================================================

void comandoAgregarProducto(int argc, char* argv[])
{
    if (argc < 5)
    {
        throw EntradaInvalidaException("Faltan datos para agregar el producto.");
    }

    string nombre = argv[2];
    double precio = convertirDouble(argv[3]);
    int stock = convertirEntero(argv[4]);

    BaseDatos baseDatos(RUTA_BASE_DATOS);
    baseDatos.conectar();

    Inventario inventario;
    cargarInventario(baseDatos, inventario);

    vector<string> ventas = obtenerLineasPorTipo(baseDatos, "VENTA");
    vector<string> finanzas = obtenerLineasPorTipo(baseDatos, "FINANZA");

    Producto productoAgregado = inventario.agregarProducto(nombre, precio, stock);

    guardarDatosSistema(baseDatos, inventario, ventas, finanzas);

    imprimirProducto(productoAgregado);
}

void comandoListarProductos()
{
    BaseDatos baseDatos(RUTA_BASE_DATOS);
    baseDatos.conectar();

    Inventario inventario;
    cargarInventario(baseDatos, inventario);

    imprimirListaProductos(inventario);
}

void comandoBuscarProducto(int argc, char* argv[])
{
    if (argc < 3)
    {
        throw EntradaInvalidaException("Falta el codigo del producto.");
    }

    int codigo = convertirEntero(argv[2]);

    BaseDatos baseDatos(RUTA_BASE_DATOS);
    baseDatos.conectar();

    Inventario inventario;
    cargarInventario(baseDatos, inventario);

    Producto* producto = inventario.buscarPorCodigo(codigo);

    imprimirProducto(*producto);
}

void comandoEliminarProducto(int argc, char* argv[])
{
    if (argc < 3)
    {
        throw EntradaInvalidaException("Falta el codigo del producto.");
    }

    int codigo = convertirEntero(argv[2]);

    BaseDatos baseDatos(RUTA_BASE_DATOS);
    baseDatos.conectar();

    Inventario inventario;
    cargarInventario(baseDatos, inventario);

    vector<string> ventas = obtenerLineasPorTipo(baseDatos, "VENTA");
    vector<string> finanzas = obtenerLineasPorTipo(baseDatos, "FINANZA");

    inventario.eliminarProducto(codigo);

    guardarDatosSistema(baseDatos, inventario, ventas, finanzas);

    cout << "OK|Producto eliminado correctamente." << endl;
}

//==================================================
// COMANDOS VENTAS
//==================================================

void comandoRealizarVenta(int argc, char* argv[])
{
    if (argc < 5)
    {
        throw EntradaInvalidaException(
            "Faltan datos. Use: realizar_venta codigo cantidad vendedor"
        );
    }

    int codigoProducto = convertirEntero(argv[2]);
    int cantidad = convertirEntero(argv[3]);
    string vendedor = argv[4];

    BaseDatos baseDatos(RUTA_BASE_DATOS);
    baseDatos.conectar();

    Inventario inventario;
    cargarInventario(baseDatos, inventario);

    vector<string> ventasGuardadas = obtenerLineasPorTipo(baseDatos, "VENTA");
    vector<string> finanzas = obtenerLineasPorTipo(baseDatos, "FINANZA");

    int idVenta = calcularSiguienteIdVenta(ventasGuardadas);

    Venta venta(vendedor);

    venta.agregarDetalle(
        inventario,
        codigoProducto,
        cantidad
    );

    venta.confirmar(inventario);

    vector<DetalleVenta> detalles = venta.obtenerDetalles();

    if (detalles.empty())
    {
        throw VentaVaciaException("No se genero detalle de venta.");
    }

    DetalleVenta detalle = detalles[0];

    string lineaVenta =
        "VENTA|" +
        to_string(idVenta) + "|" +
        venta.obtenerFecha() + "|" +
        venta.obtenerHora() + "|" +
        limpiarSeparadores(venta.obtenerVendedor()) + "|" +
        to_string(detalle.obtenerCodigoProducto()) + "|" +
        limpiarSeparadores(detalle.obtenerNombreProducto()) + "|" +
        to_string(detalle.obtenerCantidad()) + "|" +
        convertirPrecioTexto(detalle.obtenerPrecioUnitario()) + "|" +
        convertirPrecioTexto(venta.calcularTotal());

    ventasGuardadas.push_back(lineaVenta);

    guardarDatosSistema(baseDatos, inventario, ventasGuardadas, finanzas);

    imprimirVenta(
        idVenta,
        venta.obtenerFecha(),
        venta.obtenerHora(),
        venta.obtenerVendedor(),
        detalle.obtenerCodigoProducto(),
        detalle.obtenerNombreProducto(),
        detalle.obtenerCantidad(),
        detalle.obtenerPrecioUnitario(),
        venta.calcularTotal()
    );
}

void comandoListarVentas()
{
    BaseDatos baseDatos(RUTA_BASE_DATOS);
    baseDatos.conectar();

    vector<string> ventas = obtenerLineasPorTipo(baseDatos, "VENTA");

    imprimirListaVentas(ventas);
}

//==================================================
// COMANDOS FINANZAS
//==================================================

void comandoRegistrarGasto(int argc, char* argv[])
{
    if (argc < 4)
    {
        throw EntradaInvalidaException(
            "Faltan datos. Use: registrar_gasto descripcion monto"
        );
    }

    string descripcion = argv[2];
    double monto = convertirDouble(argv[3]);

    BaseDatos baseDatos(RUTA_BASE_DATOS);
    baseDatos.conectar();

    vector<string> finanzas = obtenerLineasPorTipo(baseDatos, "FINANZA");

    int id = calcularSiguienteIdFinanza(finanzas);

    RegistroFinanciero registro;
    registro.registrarGasto(descripcion, monto);

    Gasto gasto = registro.obtenerGastos()[0];

    string linea =
        "FINANZA|" +
        to_string(id) + "|" +
        gasto.obtenerFecha() + "|" +
        gasto.obtenerTipo() + "|" +
        limpiarSeparadores(gasto.obtenerDescripcion()) + "|" +
        convertirPrecioTexto(gasto.obtenerMonto());

    baseDatos.guardarLinea(linea);

    imprimirMovimientoFinanciero(
        id,
        gasto.obtenerFecha(),
        gasto.obtenerTipo(),
        gasto.obtenerDescripcion(),
        gasto.obtenerMonto()
    );
}

void comandoRegistrarInversion(int argc, char* argv[])
{
    if (argc < 4)
    {
        throw EntradaInvalidaException(
            "Faltan datos. Use: registrar_inversion descripcion monto"
        );
    }

    string descripcion = argv[2];
    double monto = convertirDouble(argv[3]);

    BaseDatos baseDatos(RUTA_BASE_DATOS);
    baseDatos.conectar();

    vector<string> finanzas = obtenerLineasPorTipo(baseDatos, "FINANZA");

    int id = calcularSiguienteIdFinanza(finanzas);

    RegistroFinanciero registro;
    registro.registrarInversion(descripcion, monto);

    Inversion inversion = registro.obtenerInversiones()[0];

    string linea =
        "FINANZA|" +
        to_string(id) + "|" +
        inversion.obtenerFecha() + "|" +
        inversion.obtenerTipo() + "|" +
        limpiarSeparadores(inversion.obtenerDescripcion()) + "|" +
        convertirPrecioTexto(inversion.obtenerMonto());

    baseDatos.guardarLinea(linea);

    imprimirMovimientoFinanciero(
        id,
        inversion.obtenerFecha(),
        inversion.obtenerTipo(),
        inversion.obtenerDescripcion(),
        inversion.obtenerMonto()
    );
}

void comandoListarFinanzas()
{
    BaseDatos baseDatos(RUTA_BASE_DATOS);
    baseDatos.conectar();

    vector<string> finanzas = obtenerLineasPorTipo(baseDatos, "FINANZA");

    imprimirListaFinanzas(finanzas);
}

//==================================================
// MAIN
//==================================================
//==================================================
// CARGAR REGISTRO DE VENTAS PARA REPORTES
// Lee lineas:
// VENTA|id|fecha|hora|vendedor|codigo|producto|cantidad|precio|total
//==================================================

void cargarRegistroVentas(
    BaseDatos& baseDatos,
    RegistroVentas& registroVentas
)
{
    vector<string> ventas = obtenerLineasPorTipo(baseDatos, "VENTA");

    for (const string& linea : ventas)
    {
        vector<string> partes = dividir(linea, '|');

        if (partes.size() == 10 && partes[0] == "VENTA")
        {
            int id = convertirEntero(partes[1]);
            string fecha = partes[2];
            string hora = partes[3];
            string vendedor = partes[4];
            int codigoProducto = convertirEntero(partes[5]);
            string nombreProducto = partes[6];
            int cantidad = convertirEntero(partes[7]);
            double precio = convertirDouble(partes[8]);

            DetalleVenta detalle(
                codigoProducto,
                nombreProducto,
                cantidad,
                precio
            );

            vector<DetalleVenta> detalles;
            detalles.push_back(detalle);

            Venta ventaGuardada(
                id,
                fecha,
                hora,
                vendedor,
                detalles,
                true
            );

            registroVentas.registrarVenta(ventaGuardada);
        }
    }
}

//==================================================
// CARGAR REGISTRO FINANCIERO PARA REPORTES
// Lee lineas:
// FINANZA|id|fecha|tipo|descripcion|monto
//==================================================

void cargarRegistroFinanciero(
    BaseDatos& baseDatos,
    RegistroFinanciero& registroFinanciero
)
{
    vector<string> finanzas = obtenerLineasPorTipo(baseDatos, "FINANZA");

    for (const string& linea : finanzas)
    {
        vector<string> partes = dividir(linea, '|');

        if (partes.size() == 6 && partes[0] == "FINANZA")
        {
            int id = convertirEntero(partes[1]);
            string fecha = partes[2];
            string tipo = partes[3];
            string descripcion = partes[4];
            double monto = convertirDouble(partes[5]);

            if (tipo == "GASTO")
            {
                registroFinanciero.cargarGastoGuardado(
                    id,
                    fecha,
                    descripcion,
                    monto
                );
            }
            else if (tipo == "INVERSION")
            {
                registroFinanciero.cargarInversionGuardada(
                    id,
                    fecha,
                    descripcion,
                    monto
                );
            }
        }
    }
}

//==================================================
// IMPRIMIR REPORTE PARA ELECTRON
// OK|REPORTE|titulo|periodo|cantidadVentas|totalVendido|totalGastos|totalInversiones|gananciaNeta
//==================================================

void imprimirResumenReporte(const ResumenReporte& resumen)
{
    cout << "OK|REPORTE|"
         << resumen.titulo << "|"
         << resumen.periodo << "|"
         << resumen.cantidadVentas << "|"
         << fixed << setprecision(2) << resumen.totalVendido << "|"
         << fixed << setprecision(2) << resumen.totalGastos << "|"
         << fixed << setprecision(2) << resumen.totalInversiones << "|"
         << fixed << setprecision(2) << resumen.gananciaNeta
         << endl;
}

//==================================================
// COMANDO: REPORTE DIARIO
// backend.exe generar_reporte_diario 2026-06-14
//==================================================

void comandoGenerarReporteDiario(int argc, char* argv[])
{
    if (argc < 3)
    {
        throw EntradaInvalidaException(
            "Falta la fecha. Use: generar_reporte_diario YYYY-MM-DD"
        );
    }

    string fecha = argv[2];

    BaseDatos baseDatos(RUTA_BASE_DATOS);
    baseDatos.conectar();

    RegistroVentas registroVentas;
    RegistroFinanciero registroFinanciero;

    cargarRegistroVentas(baseDatos, registroVentas);
    cargarRegistroFinanciero(baseDatos, registroFinanciero);

    ReporteDiario reporte(
        registroVentas,
        registroFinanciero,
        fecha
    );

    ResumenReporte resumen = reporte.generar();

    imprimirResumenReporte(resumen);
}

//==================================================
// COMANDO: REPORTE MENSUAL
// backend.exe generar_reporte_mensual 2026-06
//==================================================

void comandoGenerarReporteMensual(int argc, char* argv[])
{
    if (argc < 3)
    {
        throw EntradaInvalidaException(
            "Falta el mes. Use: generar_reporte_mensual YYYY-MM"
        );
    }

    string mes = argv[2];

    BaseDatos baseDatos(RUTA_BASE_DATOS);
    baseDatos.conectar();

    RegistroVentas registroVentas;
    RegistroFinanciero registroFinanciero;

    cargarRegistroVentas(baseDatos, registroVentas);
    cargarRegistroFinanciero(baseDatos, registroFinanciero);

    ReporteMensual reporte(
        registroVentas,
        registroFinanciero,
        mes
    );

    ResumenReporte resumen = reporte.generar();

    imprimirResumenReporte(resumen);
}
//==================================================
// USUARIOS / LOGIN
//==================================================

GestorUsuarios crearGestorUsuarios()
{
    GestorUsuarios gestor;

    gestor.registrarAdministrador(
        "admin",
        "1234",
        "Grupito"
    );

    gestor.registrarEmpleado(
        "brayan",
        "1234",
        "Cajero Brayan"
    );

    gestor.registrarEmpleado(
        "sebastian",
        "1234",
        "Cajero Sebastian"
    );

    gestor.registrarEmpleado(
        "nicol",
        "1234",
        "Cajera Nicol"
    );

    gestor.registrarEmpleado(
        "melvin",
        "1234",
        "Cajero Melvin"
    );

    return gestor;
}

//==================================================
// COMANDO: INICIAR SESION
// backend.exe iniciar_sesion admin 1234
//==================================================

void comandoIniciarSesion(int argc, char* argv[])
{
    if (argc < 4)
    {
        throw EntradaInvalidaException(
            "Faltan datos. Use: iniciar_sesion usuario clave"
        );
    }

    string nombreUsuario = argv[2];
    string clave = argv[3];

    GestorUsuarios gestor = crearGestorUsuarios();

    Usuario* usuario = gestor.iniciarSesion(
        nombreUsuario,
        clave
    );

    cout << "OK|USUARIO|"
         << usuario->obtenerId() << "|"
         << usuario->obtenerNombreUsuario() << "|"
         << usuario->obtenerNombreCompleto() << "|"
         << usuario->obtenerRol() << "|"
         << usuario->puedeGestionarUsuarios()
         << endl;
}
int main(int argc, char* argv[])
{
    try
    {
        if (argc < 2)
        {
            throw EntradaInvalidaException("No se indico ninguna accion.");
        }

        string accion = argv[1];

        if (accion == "agregar_producto")
        {
            comandoAgregarProducto(argc, argv);
        }
        else if (accion == "listar_productos")
        {
            comandoListarProductos();
        }
        else if (accion == "buscar_producto")
        {
            comandoBuscarProducto(argc, argv);
        }
        else if (accion == "eliminar_producto")
        {
            comandoEliminarProducto(argc, argv);
        }
        else if (accion == "realizar_venta")
        {
            comandoRealizarVenta(argc, argv);
        }
        else if (accion == "listar_ventas")
        {
            comandoListarVentas();
        }
        else if (accion == "registrar_gasto")
        {
            comandoRegistrarGasto(argc, argv);
        }
        else if (accion == "registrar_inversion")
        {
            comandoRegistrarInversion(argc, argv);
        }
        else if (accion == "listar_finanzas")
        {
            comandoListarFinanzas();
        }
        else if (accion == "generar_reporte_diario")
        {
            comandoGenerarReporteDiario(argc, argv);
        }
        else if (accion == "generar_reporte_mensual")
        {
            comandoGenerarReporteMensual(argc, argv);
        }
        else if (accion == "iniciar_sesion")
        {
            comandoIniciarSesion(argc, argv);
        }
        else
        {
            throw EntradaInvalidaException("Accion no reconocida.");
        }

        return 0;
    }
    catch (const ExcepcionTienda& error)
    {
        cout << "ERROR|" << error.what() << endl;
        return 1;
    }
    catch (const exception& error)
    {
        cout << "ERROR|" << error.what() << endl;
        return 2;
    }
}