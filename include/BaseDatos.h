#pragma once
#include <string>
#include <fstream>
#include <vector>
#include <sstream>
#include "Excepciones.h"

using namespace std;

// BASE DE DATOS SIMPLE EN ARCHIVO
// Sirve para guardar, leer y sobrescribir datos.
// Luego se puede cambiar por SQLite.

class BaseDatos
{
private:

    string rutaArchivo;
    bool conectada;

    void validarConexion() const
    {
        if (!conectada)
        {
            throw ExcepcionTienda(
                "La base de datos no esta conectada."
            );
        }
    }

public:

    BaseDatos(const string& ruta)
    {
        if (ruta.empty())
        {
            throw ExcepcionValidacion(
                "La ruta de la base de datos no puede estar vacia."
            );
        }

        rutaArchivo = ruta;
        conectada = false;
    }
    void conectar()
    {
        ofstream archivo(rutaArchivo, ios::app);

        if (!archivo.is_open())
        {
            throw ExcepcionTienda(
                "No se pudo abrir la base de datos."
            );
        }
        conectada = true;
        archivo.close();
    }
    void desconectar()
    {
        conectada = false;
    }
    bool estaConectada() const
    {
        return conectada;
    }
    string obtenerRuta() const
    {
        return rutaArchivo;
    }
    // GUARDAR UNA LINEA AL FINAL

    void guardarLinea(const string& linea)
    {
        validarConexion();
        if (linea.empty())
        {
            throw ExcepcionValidacion(
                "No se puede guardar una linea vacia."
            );
        }
        ofstream archivo(rutaArchivo, ios::app);
        if (!archivo.is_open())
        {
            throw ExcepcionTienda(
                "No se pudo escribir en la base de datos."
            );
        }
        archivo << linea << endl;
        archivo.close();
    }

    // LEER TODAS LAS LINEAS

    vector<string> leerLineas()
    {
        validarConexion();
        vector<string> lineas;
        ifstream archivo(rutaArchivo);
        if (!archivo.is_open())
        {
            throw ExcepcionTienda(
                "No se pudo leer la base de datos."
            );
        }
        string linea;
        while (getline(archivo, linea))
        {
            if (!linea.empty())
            {
                lineas.push_back(linea);
            }
        }
        archivo.close();
        return lineas;
    }
    // SOBRESCRIBIR TODO EL ARCHIVO
    void sobrescribirLineas(const vector<string>& lineas)
    {
        validarConexion();
        ofstream archivo(rutaArchivo, ios::trunc);
        if (!archivo.is_open())
        {
            throw ExcepcionTienda(
                "No se pudo sobrescribir la base de datos."
            );
        }
        for (const string& linea : lineas)
        {
            if (!linea.empty())
            {
                archivo << linea << endl;
            }
        }
        archivo.close();
    }
    // BORRAR TODO EL CONTENIDO
    void limpiar()
    {
        validarConexion();

        ofstream archivo(rutaArchivo, ios::trunc);

        if (!archivo.is_open())
        {
            throw ExcepcionTienda(
                "No se pudo limpiar la base de datos."
            );
        }

        archivo.close();
    }
    // LEER TODO COMO TEXTO
    string leerTexto()
    {
        validarConexion();
        ifstream archivo(rutaArchivo);
        if (!archivo.is_open())
        {
            throw ExcepcionTienda(
                "No se pudo leer la base de datos."
            );
        }
        stringstream contenido;
        contenido << archivo.rdbuf();
        archivo.close();
        return contenido.str();
    }
    // SOBRESCRIBIR TODO COMO TEXTO
    void sobrescribirTexto(const string& texto)
    {
        validarConexion();
        ofstream archivo(rutaArchivo, ios::trunc);

        if (!archivo.is_open())
        {
            throw ExcepcionTienda(
                "No se pudo escribir en la base de datos."
            );
        }
        archivo << texto;
        archivo.close();
    }
};