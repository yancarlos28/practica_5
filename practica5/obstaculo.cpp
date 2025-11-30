#include "obstaculo.h"
#include <algorithm>
#include <cmath>

Obstaculo::Obstaculo(double x_, double y_,double ancho_, double alto_,double e_)
    : x(x_),
    y(y_),
    ancho(ancho_),
    alto(alto_),
    e(e_)
{
}

// Detectamos colisión círculo-rectángulo usando el punto más cercano
bool Obstaculo::hayColision(const Particula& p) const {
    // Punto más cercano del rectángulo al centro de la partícula
    double closestX = std::max(x, std::min(p.x, x + ancho));
    double closestY = std::max(y, std::min(p.y, y + alto));

    double dx = p.x - closestX;
    double dy = p.y - closestY;

    double distancia2 = dx*dx + dy*dy;
    return distancia2 <= (p.radio * p.radio);
}

// Resolvemos como colisión inelástica contra el lado más cercano
void Obstaculo::resolverColision(Particula& p) const {
    if (!hayColision(p)) return;

    // Distancias (en valor absoluto) desde el centro de la partícula
    // a cada lado del rectángulo
    double distIzq   = std::abs(p.x - x);
    double distDer   = std::abs(p.x - (x + ancho));
    double distAbajo = std::abs(p.y - y);
    double distArriba= std::abs(p.y - (y + alto));

    // Determinamos con qué lado "chocó" (el más cercano)
    double minDist = distIzq;
    char lado = 'I'; // I = izquierda, D = derecha, A = arriba, B = abajo

    if (distDer < minDist) {
        minDist = distDer;
        lado = 'D';
    }
    if (distAbajo < minDist) {
        minDist = distAbajo;
        lado = 'B';
    }
    if (distArriba < minDist) {
        minDist = distArriba;
        lado = 'A';
    }

    // Ahora aplicamos el rebote inelástico
    // v_perp' = -e * v_perp
    // v_paralelo se mantiene igual

    switch (lado) {
    case 'I': // lado izquierdo: normal horizontal
    case 'D': // lado derecho: normal horizontal
        // componente perpendicular = vx
        p.vx = -e * p.vx;
        // corregimos ligeramente la posición para que no "se meta" en el obstáculo
        if (lado == 'I') {
            // está a la izquierda del bloque
            p.x = x - p.radio;
        } else {
            // está a la derecha del bloque
            p.x = x + ancho + p.radio;
        }
        break;

    case 'B': // lado inferior: normal vertical
    case 'A': // lado superior: normal vertical
        // componente perpendicular = vy
        p.vy = -e * p.vy;
        // corregimos posición
        if (lado == 'B') {
            // está debajo del bloque
            p.y = y - p.radio;
        } else {
            // está encima del bloque
            p.y = y + alto + p.radio;
        }
        break;
    default:
        break;
    }
}
