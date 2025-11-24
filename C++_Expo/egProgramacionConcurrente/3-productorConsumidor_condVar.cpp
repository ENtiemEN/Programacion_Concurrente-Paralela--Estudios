/*
    Implementa una solución Productor-Consumidor utilizando `condition-variable`, herramienta de sincronización para coordinar las actividades entre hilos en tu programa.

    1. `unique_lock`:
    `std::unique_lock` es un mecanismo de bloqueo de un mutex, pero con una diferencia respecto a `std::lock_guard`. 
    `unique_lock` se utiliza para bloquear un mutex de manera flexible. Permite adquirir y liberar el mutex de manera manual, lo que da mayor control sobre el tiempo que el mutex está bloqueado. (e.g --> cuando se quiere bloquear/desbloquear un mutex varias veces dentro de un bloque de código).

    2. `condition_variable`:
    Herramienta que se usa para permitir sincronización entre hilos. Permite que un hilo espere hasta que otro hilo le notifique que ha ocurrido algo en específico. (e.g. --> útil en situaciones en las que un hilo debe esperar hasta que otro hilo realice algún trabajo -- Patrón productor-consumidor)

    Método `wait`: un Hilo puede esperar una condicion, liberando el mutex asociado mientras espera y volviendo a bloquearlo cuando se despierte.

    // `notify_one` --> método usado para notificar a un solo hilo que está esperando en la `condition_variable` que puede continuar su ejecución

    // `notify_all` --> método notifica a todos los hilos que están esperando que pueden continuar.

    3. `lock_guard`:
    mecanismo de bloqueo de un mutex que garantiza que el mutex se bloquee cuando se crea el objeto `lock_guard` y se desbloquea automáticamente cuando el objeto sale de su alcance (cuando termina el bloque de código {})

*/
#include <iostream>
#include <thread>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <chrono>

// Recursos compartidos
std::queue<int> cola_de_pizzas; // "mostrador"
std::mutex candado_mostrador; // Protege acceso a la cola
std::condition_variable campana; //avisar cuando hay pizza en la lista

// flag
bool jornada_terminada = false;

void cocinero(int id) {
    for (int i = 1; i <= 5; ++i) {
        std::this_thread::sleep_for(std::chrono::milliseconds(500)); //tiempo de horneo - hilo pasa a estado BLOCKED (no posee mutex)

        //1. Bloquear el mostrador para poner pizza
        {
            std::unique_lock<std::mutex> lock(candado_mostrador);
            int pizza_id = id * 100 + i; // ID único
            cola_de_pizzas.push(pizza_id);
            std::cout << "[Cocinero] Pizza " << pizza_id << " lista en mostrador.\n";
        } // el lock se libera aquí, "automáticamente" al cerrar las llaves (al cerrar el scope)

        //2. Tocar la campana para despertar ALGUIEN (repartidor)
        campana.notify_one();
    }
}

void repartidor(int id) {
    while (true) {
        std::unique_lock<std::mutex> lock(candado_mostrador); // el hilo adquiere el mutex (Mutex State: LOCKED)

        //3. ESPERA EFICIENTE
        // cv.wait(lock, predicado)
        campana.wait(lock, []{ return !cola_de_pizzas.empty() || jornada_terminada; }); // Predicado Verdadero -> Hilo despierta. Intenta readquirir el mutex, Predicado False -> "cola vacía" Hilo entra en BLOCKED/WAITING

        // Al despertar vuelve a adquirir el lock automáticamente.

        // verificar si hay trabajo o si no para ir a casa
        if (cola_de_pizzas.empty() && jornada_terminada) {
            std::cout << "[Repartidor " << id << "] No hay pizzas. Me voy a casa.\n";
            break;
        }

        // tomar la pizza (para ir a repartir)
        int pizza = cola_de_pizzas.front();
        cola_de_pizzas.pop();

        // desbloqueamos el mostrador (ya que se puede usar mientras repartimos)
        lock.unlock();

        // Simulamos tiempo de reparto
        std::cout << "[Repartidor " << id << "] Repartiendo pizza" << pizza << "...\n";
        std::this_thread::sleep_for(std::chrono::milliseconds(800));
    }
}

int main() {
    std::cout << "------ PIZZERIA SIMULACIÓN CONCURRENTE ------\n";

    std::thread chef(cocinero, 1);
    std::thread moto1(repartidor, 1);
    std::thread moto2(repartidor, 2);

    // Esperar a que el chef termine de cocinar todo
    chef.join();

    // Avisar que cerró la tienda
    {
        std::lock_guard<std::mutex> lock(candado_mostrador);
    }
    jornada_terminada = true;

    // Notificar a los repartidores que ya acabó la jornada
    campana.notify_all();

    moto1.join();
    moto2.join();

    std::cout << "-------- Fin del Programa --------\n";
    return 0;
}