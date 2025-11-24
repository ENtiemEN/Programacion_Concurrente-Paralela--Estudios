/*
    Vamos a simular un problema clásico: Cuenta bancaria compartida

    Ejemplo - Cuenta bancaria conjunta con 100$ entre una persona (A) y su hermano (B). Imagina que ambos van a cajeros diferentes al mismo tiempo a **depositar $10**.
    1. Hilo A: Lees el saldo $100
    2. Hilo B: Lee el saldo $100 antes de que tú termines.
    3. Calculas 100 + 10 = 110. Guardas 110
    4. B: Calcula 100 + 10 = 110 (leyó saldo viejo). Guardas 110
    5. Resultado final: 110. Se perdieron $10 en el limbo. Debería ser 120

    Esto pasa porque la operación `saldo=saldo+10` NO es atómica. La CPU divide en 3 pasos (1)Leer memoria, (2)Sumar registro, (3)Escribir memoria, si es que un hilo se mete en medio de esos pasos, corrompe los datos.

    Solucion--> std::mutex (Mutual Exclusion)
*/

#include <iostream>
#include <thread>
#include <vector>
#include <mutex>    // Librería std::mutex

// Cambiar a false para ver el problema
const bool USAR_MUTEX = false;

int contador_global = 0;

// candado
std::mutex candado;

void incrementar_contador(int id, int iteraciones) {
    for (int i = 0; i < iteraciones; ++i) {
        if (USAR_MUTEX) {
            // ZONA PROTEGIDA
            // El primer hilo que llegue cierra la puerta
            // los demás tienen que esperar en fila
            candado.lock();
        }

        // En ensamblador, son 3 instrucciones: LOAD, ADD, STORE.
        // Sin mutex los hilos se interrumpen aquí
        contador_global++;

        if (USAR_MUTEX) {
            // Abrir la puerta
            // Si olvidas esto, el programa se congela para siempre (**Deadlock**).
            candado.unlock();
        }
    }
}

int main() {
    const int NUM_HILOS = 5;
    const int ITERACIONES_POR_HILO = 100000;

    std::cout << "--- INICIO DEL TEST DE CONCURRENCIA ---\n";
    std::cout << "Objetivo: " << NUM_HILOS << " hilos x " << ITERACIONES_POR_HILO 
              << " incrementos = " << (NUM_HILOS * ITERACIONES_POR_HILO) << "\n";
    std::cout << "Modo Mutex: " << (USAR_MUTEX ? "ACTIVADO (Seguro)" : "DESACTIVADO (Peligroso)") << "\n\n";

    std::vector<std::thread> hilos;

    //1. Lanzamos los hilos
    for (int i = 0; i < NUM_HILOS; ++i) {
        hilos.push_back(std::thread(incrementar_contador,i,ITERACIONES_POR_HILO));
    } 

    //2. Esperar a que todos terminen
    for (auto& hilo : hilos) {
        hilo.join();
    }

    std::cout << "----- RESULTADOS ----\n";
    std::cout << "Contador esperado: " << NUM_HILOS * ITERACIONES_POR_HILO << "\n";
    std::cout << "Contador real: " << contador_global << "\n";

    if (contador_global == NUM_HILOS * ITERACIONES_POR_HILO) {
        std::cout << ">> ESTADO: EXITO. Las datos son consistentes. \n";
    } else {
        std::cout << ">> ESTADO: FALLO CRITICO. Condiciones de carrera (Racing Conditions) detectada.\n";
        std::cout << "  Se perdieron " << (NUM_HILOS * ITERACIONES_POR_HILO) - contador_global << " incrementos por sobreescritura.\n";
    }

    return 0;
}