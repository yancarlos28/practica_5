#ifndef PARTICULA_H
#define PARTICULA_H

#include <cmath>
#pragma once

class Particula {
public:
    int id;
    double masa;
    double radio;

    // Estado dinámico
    double x, y;     // posición
    double vx, vy;   // velocidad
    double ax, ay;   // aceleración

    bool activa;     // para marcar si sigue “viva” tras colisiones inelásticas

    // Constructor
    Particula(int id,double masa,double radio,double x0, double y0,double vx0, double vy0);

    // Configurar aceleración (por ejemplo gravedad)
    void setAceleracion(double ax_, double ay_);

    // Actualizar estado según las ecuaciones de movimiento en tiempo discreto
    void actualizar(double dt);
};


#endif // PARTICULA_H
