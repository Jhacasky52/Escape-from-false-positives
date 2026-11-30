#include <QApplication>
#include <QMessageBox>
#include "vista/VentanaPrincipal.h"
#include "control/ErrorJuego.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    // Nombre de la aplicacion: define la carpeta donde se guarda la partida
    QApplication::setApplicationName("LosQueNoVolvieron");
    QApplication::setOrganizationName("LosQueNoVolvieron");

    // Si falta un recurso (por ejemplo el mapa) o no hay memoria, el juego no puede
    // arrancar: se muestra el motivo en una ventana en vez de cerrarse sin explicacion.
    try {
        VentanaPrincipal ventana;
        ventana.show();
        return app.exec();
    } catch (const ErrorJuego &e) {
        QMessageBox::critical(nullptr, "Los que no volvieron", QString::fromStdString(e.what()));
    } catch (const std::bad_alloc &) {
        QMessageBox::critical(nullptr, "Los que no volvieron", "No hay memoria suficiente para iniciar el juego.");
    }
    return 1;
}
