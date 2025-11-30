#ifndef OBSTACULO_H
#define OBSTACULO_H

#include <vector.h>
#include <particula.h>
class Obstaculo
{
public:
    // Esquina inferior izquierda del obstáculo
    double x;
    double y;

    // Dimensiones
    double ancho;
    double alto;

    // Coeficiente de restitución (0 < e <= 1)
    // e = 1 → rebote elástico
    // e < 1 → rebote inelástico (pierde energía)
    double e;

    // Constructor
    Obstaculo(double x, double y,double ancho, double alto,double e);

    // Detecta si la partícula está colisionando con el obstáculo
    bool hayColision(const Particula& p) const;

    // Resuelve la colisión modificando la velocidad (y opcionalmente la posición)
    void resolverColision(Particula& p) const;
};

#endif // OBSTACULO_H
