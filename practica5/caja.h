#ifndef CAJA_H
#define CAJA_H

#include <vector>
#include <fstream>
#include <string>
#include "particula.h"

class Caja {
public:
    // Dimensiones de la caja (por ejemplo, [0, ancho] x [0, alto])
    double ancho;
    double alto;

    // Lista de partículas dentro de la caja
    std::vector<Particula> particulas;

    // Tiempo de simulación actual
    double tiempoActual;

    // Constructor: crea la caja y abre el archivo de salida
    Caja(double ancho, double alto, const std::string& nombreArchivo);

    // Destructor: cierra el archivo de salida
    ~Caja();

    // Agregar una partícula a la simulación
    void agregarParticula(const Particula& p);

    // Avanza la simulación un paso de tiempo dt
    void avanzarSimulacion(double dt);

private:
    std::ofstream salida;

    // Registra el estado de todas las partículas en el archivo
    void registrarEstado();
};


#endif // CAJA_H
