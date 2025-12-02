// main.cpp
#include <iostream>
#include "Caja.h"
#include "particula.h"
#include "obstaculo.h"

int main() {
    // 1. Crear la caja (área rectangular)
    //    Caja de 100 x 100 unidades
    Caja caja(100.0, 100.0, "salida.txt");

    // 2. Crear AL MENOS 4 partículas
    // id, masa, radio, x0, y0, vx0, vy0
    Particula p1(0, 1.0, 2.0, 15.0, 80.0,  8.0,  0.0);
    Particula p2(1, 1.5, 2.5, 80.0, 70.0, -6.0, -2.0);
    Particula p3(2, 2.0, 3.0, 20.0, 20.0,  4.0,  5.0);
    Particula p4(3, 1.2, 2.0, 85.0, 25.0, -3.0,  6.0);

    // 3. Asignar aceleración (opcional).
    //    Aquí uso gravedad hacia abajo: ay = -9.8
    p1.setAceleracion(0.0, -9.8);
    p2.setAceleracion(0.0, -9.8);
    p3.setAceleracion(0.0, -9.8);
    p4.setAceleracion(0.0, -9.8);

    // 4. Agregar las partículas a la caja
    caja.agregarParticula(p1);
    caja.agregarParticula(p2);
    caja.agregarParticula(p3);
    caja.agregarParticula(p4);

    // 5. Crear los 4 obstáculos cuadrados estáticos
    //    Obstaculo(x, y, ancho, alto, e)
    //    (x, y) = esquina inferior izquierda
    //    e = coeficiente de restitución inelástico (0 < e <= 1)

    Obstaculo o1(20.0, 20.0, 10.0, 10.0, 0.6);  // cuadrado abajo-izquierda
    Obstaculo o2(60.0, 20.0, 10.0, 10.0, 0.6);  // abajo-derecha
    Obstaculo o3(20.0, 60.0, 10.0, 10.0, 0.6);  // arriba-izquierda
    Obstaculo o4(60.0, 60.0, 10.0, 10.0, 0.6);  // arriba-derecha

    // 6. Agregar los obstáculos a la caja
    caja.agregarObstaculo(o1);
    caja.agregarObstaculo(o2);
    caja.agregarObstaculo(o3);
    caja.agregarObstaculo(o4);

    // 7. Parámetros de simulación
    double dt = 0.01;          // paso de tiempo
    double tiempoFinal = 10.0; // simular 10 segundos

    // 8. Bucle de simulación en tiempo discreto
    while (caja.tiempoActual < tiempoFinal) {
        caja.avanzarSimulacion(dt);
    }

    std::cout << "Simulacion terminada. Datos en salida.txt\n";
    return 0;
}
