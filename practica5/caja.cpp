// Caja.cpp
#include "Caja.h"

Caja::Caja(double ancho_, double alto_, const std::string& nombreArchivo)
    : ancho(ancho_),
    alto(alto_),
    tiempoActual(0.0),
    salida(nombreArchivo)
{
    if (salida.is_open()) {
        salida << "# Formato:\n";
        salida << "# S tiempo id x y vx vy\n";
        salida << "# C tiempo tipo datos...\n";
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

void Caja::agregarObstaculo(const Obstaculo& o) {
    obstaculos.push_back(o);
}

void Caja::avanzarSimulacion(double dt) {
    // 1. Actualizar el estado dinámico de cada partícula
    for (std::size_t i = 0; i < particulas.size(); ++i) {
        Particula& p = particulas[i];
        if (!p.activa) {
            continue;
        }
        p.actualizar(dt);
    }

    // 2. Colisiones con paredes
    manejarColisionesConParedes();

    // 3. Colisiones con obstáculos
    manejarColisionesConObstaculos();

    // 4. Colisiones partícula–partícula
    manejarColisionesEntreParticulas();

    // 5. Actualizar el tiempo
    tiempoActual += dt;

    // 6. Registrar el estado actual en el archivo
    registrarEstado();
}

void Caja::registrarEstado() {
    if (!salida.is_open()) {
        return;
    }

    // Formato:
    // S tiempo id x y vx vy
    for (std::size_t i = 0; i < particulas.size(); ++i) {
        const Particula& p = particulas[i];
        if (!p.activa) {
            continue;
        }

        salida << "S "
               << tiempoActual << " "
               << p.id << " "
               << p.x << " " << p.y << " "
               << p.vx << " " << p.vy << "\n";
    }
}


//colisiones
void Caja::manejarColisionesConParedes() {
    for (std::size_t i = 0; i < particulas.size(); ++i) {
        Particula& p = particulas[i];

        if (!p.activa) {
            continue;
        }

        // Pared izquierda
        if (p.x - p.radio < 0.0) {
            p.x = p.radio;
            p.vx = -p.vx;

            if (salida.is_open()) {
                salida << "C "
                       << tiempoActual << " "
                       << "WALL "
                       << p.id << " LEFT\n";
            }
        }

        // Pared derecha
        if (p.x + p.radio > ancho) {
            p.x = ancho - p.radio;
            p.vx = -p.vx;

            if (salida.is_open()) {
                salida << "C "
                       << tiempoActual << " "
                       << "WALL "
                       << p.id << " RIGHT\n";
            }
        }

        // Pared inferior
        if (p.y - p.radio < 0.0) {
            p.y = p.radio;
            p.vy = -p.vy;

            if (salida.is_open()) {
                salida << "C "
                       << tiempoActual << " "
                       << "WALL "
                       << p.id << " BOTTOM\n";
            }
        }

        // Pared superior
        if (p.y + p.radio > alto) {
            p.y = alto - p.radio;
            p.vy = -p.vy;

            if (salida.is_open()) {
                salida << "C "
                       << tiempoActual << " "
                       << "WALL "
                       << p.id << " TOP\n";
            }
        }
    }
}


void Caja::manejarColisionesConObstaculos() {
    for (std::size_t i = 0; i < particulas.size(); ++i) {
        Particula& p = particulas[i];

        if (!p.activa) {
            continue;
        }

        for (std::size_t j = 0; j < obstaculos.size(); ++j) {
            Obstaculo& o = obstaculos[j];

            if (o.hayColision(p)) {
                o.resolverColision(p);

                if (salida.is_open()) {
                    salida << "C "
                           << tiempoActual << " "
                           << "OBST "
                           << p.id << " "
                           << j << "\n";   // j = índice del obstáculo
                }
            }
        }
    }
}


void Caja::manejarColisionesEntreParticulas() {
    int n = static_cast<int>(particulas.size());

    for (int i = 0; i < n; ++i) {
        Particula& p1 = particulas[i];
        if (!p1.activa) {
            continue;
        }

        for (int j = i + 1; j < n; ++j) {
            Particula& p2 = particulas[j];
            if (!p2.activa) {
                continue;
            }

            double dx = p1.x - p2.x;
            double dy = p1.y - p2.y;
            double dist2 = dx * dx + dy * dy;
            double radios = p1.radio + p2.radio;
            double radios2 = radios * radios;

            if (dist2 <= radios2) {
                // Masa total
                double M = p1.masa + p2.masa;

                // Centro de masa
                double x_nueva = (p1.masa * p1.x + p2.masa * p2.x) / M;
                double y_nueva = (p1.masa * p1.y + p2.masa * p2.y) / M;

                // Velocidad por conservación de momento
                double vx_nueva = (p1.masa * p1.vx + p2.masa * p2.vx) / M;
                double vy_nueva = (p1.masa * p1.vy + p2.masa * p2.vy) / M;

                // Radio nuevo
                double r_nueva = std::sqrt(p1.radio * p1.radio +
                                           p2.radio * p2.radio);

                int nuevoId = static_cast<int>(particulas.size());

                Particula pNueva(nuevoId,
                                 M,
                                 r_nueva,
                                 x_nueva,
                                 y_nueva,
                                 vx_nueva,
                                 vy_nueva);

                pNueva.ax = p1.ax;
                pNueva.ay = p1.ay;

                // Marcar las viejas como inactivas
                p1.activa = false;
                p2.activa = false;

                // Registrar la colisión antes de añadir la nueva, para que se vea claro
                if (salida.is_open()) {
                    salida << "C "
                           << tiempoActual << " "
                           << "PP "
                           << p1.id << " "
                           << p2.id << " "
                           << nuevoId << "\n";
                }

                // Añadir la nueva partícula
                particulas.push_back(pNueva);

                // Salir del bucle j para esta p1
                break;
            }
        }
    }
}

