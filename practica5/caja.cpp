// Caja.cpp
#include "Caja.h"

Caja::Caja(double ancho_, double alto_, const std::string& nombreArchivo)
    : ancho(ancho_),
    alto(alto_),
    tiempoActual(0.0),
    salida(nombreArchivo)
{
    // Opcional: escribir encabezado en el archivo
    // Por ejemplo: tiempo, id, x, y, vx, vy
    if (salida.is_open()) {
        salida << "# tiempo id x y vx vy\n";
    }
}

Caja::~Caja() {
    if (salida.is_open()) {
        salida.close();
    }
}

void Caja::agregarParticula(const Particula& p) {
    particulas.push_back(p);
}

void Caja::avanzarSimulacion(double dt) {
    // 1. Actualizar el estado dinámico de cada partícula
    for (auto& p : particulas) {
        if (!p.activa) continue;  // por si luego manejamos fusiones
        p.actualizar(dt);
    }

    // 2. (Más adelante) aquí irán las colisiones:
    //    - manejarColisionesConParedes();
    //    - manejarColisionesConObstaculos();
    //    - manejarColisionesEntreParticulas();

    // 3. Actualizar el tiempo
    tiempoActual += dt;

    // 4. Registrar el estado actual en el archivo
    registrarEstado();
}

void Caja::registrarEstado() {
    if (!salida.is_open()) return;

    // Formato simple: una línea por partícula
    // tiempoActual id x y vx vy
    for (const auto& p : particulas) {
        if (!p.activa) continue; // si luego se fusionan, puedes omitir inactivas
        salida << tiempoActual << " "
               << p.id << " "
               << p.x << " " << p.y << " "
               << p.vx << " " << p.vy << "\n";
    }
}
