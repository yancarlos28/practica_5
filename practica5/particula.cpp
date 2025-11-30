// Particula.cpp
#include "particula.h"

Particula::Particula(int id,
                     double masa,
                     double radio,
                     double x0, double y0,
                     double vx0, double vy0)
    : id(id),
    masa(masa),
    radio(radio),
    x(x0), y(y0),
    vx(vx0), vy(vy0),
    ax(0.0), ay(0.0),
    activa(true)
{
}

void Particula::setAceleracion(double ax_, double ay_) {
    ax = ax_;
    ay = ay_;
}

void Particula::actualizar(double dt) {
    // 1. actualizar velocidad
    vx += ax * dt;
    vy += ay * dt;

    // 2. actualizar posición
    x += vx * dt;
    y += vy * dt;
}
