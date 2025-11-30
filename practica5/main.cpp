#include <iostream>
#include "Caja.h"

int main() {
    // Crear una caja de 100x100 y un archivo de salida
    Caja caja(100.0, 100.0, "salida.txt");

    // Crear una partícula y ponerle, por ejemplo, gravedad
    Particula p1(0, 1.0, 1.0, 10.0, 50.0, 5.0, 0.0);
    p1.setAceleracion(0.0, -9.8);  // gravedad hacia abajo

    caja.agregarParticula(p1);

    double dt = 0.01;
    double tiempoFinal = 2.0;

    while (caja.tiempoActual < tiempoFinal) {
        caja.avanzarSimulacion(dt);
    }

    std::cout << "Simulacion terminada.\n";
    return 0;
}
