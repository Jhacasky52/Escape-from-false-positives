#ifndef ERRORJUEGO_H
#define ERRORJUEGO_H

#include <stdexcept>
#include <string>
#include <QString>

// Jerarquia propia de excepciones del juego.
//
// Se hereda de std::runtime_error (y no de una clase de Qt) porque:
//  - es el tipo estandar para errores que solo se conocen en tiempo de ejecucion
//    (un archivo que no existe, un JSON danado), a diferencia de std::logic_error;
//  - what() ya guarda el mensaje, asi que la capa grafica puede mostrarlo sin saber
//    de que clase concreta vino el error;
//  - con una clase base comun (ErrorJuego) la vista puede atrapar cualquier error del
//    juego en un solo catch, o uno especifico (ErrorPartida) cuando necesita reaccionar distinto.
//
// Uso:
//   try { Partida::cargar(juego, ruta); }
//   catch (const ErrorPartida &e) { aviso(e.what()); }
class ErrorJuego : public std::runtime_error
{
public:
    explicit ErrorJuego(const QString &mensaje)
        : std::runtime_error(mensaje.toStdString()) {}
};

// La partida guardada no existe, esta danada o no corresponde a este juego.
class ErrorPartida : public ErrorJuego
{
public:
    explicit ErrorPartida(const QString &mensaje)
        : ErrorJuego("Partida guardada: " + mensaje) {}
};

// Falta un recurso del juego o esta mal formado (por ejemplo el mapa de la selva).
class ErrorRecurso : public ErrorJuego
{
public:
    ErrorRecurso(const QString &recurso, const QString &mensaje)
        : ErrorJuego("Recurso " + recurso + ": " + mensaje) {}
};

#endif
