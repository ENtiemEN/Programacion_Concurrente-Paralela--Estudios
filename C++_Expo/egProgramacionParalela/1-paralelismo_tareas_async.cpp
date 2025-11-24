#include <iostream>
#include <future>
#include <chrono>
#include <cmath>
#include <thread>

// función pesada 1
double calculo_matematico_pesado(double base, double iteraciones) {
    std::cout << "[Nucleo " << std::this_thread::get_id() << "] Iniciando calculo pesado...\n";
    double resultado = 0;
    for (int i = 0; i < iteraciones; ++i) {
        resultado += std::sin(base * i) * std::cos(base * i); 
    }
    return resultado;
}

//función pesada 2
long long suma_recursiva(int n) {
    std::cout << "[Nucleo " << std::this_thread::get_id() << "] Iniciando suma recursiva ...\n";
    if (n <= 1) return 1;
    // simulamos carga artificial
    std::this_thread::sleep_for(std::chrono::milliseconds(1));
    return n + suma_recursiva(n-1);
}

int main() {
    std::cout << "--- INICIO DE PARALELISMO DE TAREAS ---\n";
    std::cout << "Hilo Principal ID: " << std::this_thread::get_id() << "\n\n";

    auto start = std::chrono::high_resolution_clock::now();

    //1. Lanzamiento ASINCRÓNICO (PARALELO)
    // std::async lanza la función en otro hilo y nos da un ("future" - "ticket")
    // std::launch::async obliga a crear un nuevo hilo (fuerza paralelismo)
    std::cout << "Lanzando tarea 1 (Cálculo matemático) ...\n";
    std::future<double> resultado_futuro_1 = std::async(std::launch::async, calculo_matematico_pesado, 3.1416, 100000000);

    std::cout << "Lanzando tarea 2 (Suma Recursiva)...\n";
    std::future<long long> resultado_futuro_2 = std::async(std::launch::async, suma_recursiva, 2000);

    //2. El hilo principal sigue trabajando
    std::cout << "[Main] Mientras ellos calculan, yo hago otras cosas ...\n";
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    std::cout << "[Main] Ya terminé mis cosas. Voy a esperar los resultados.\n";

    //3. RECOLECCIÓN DE RESULTADOS (.get())
    // .get() es BLOQUEANTE. si el cálculo no ha terminado, el main se detiene aquí a esperar
    // una vez llamas a .get(), el "future" se consume y no se puede volver a usar.

    double val1 = resultado_futuro_1.get(); 
    std::cout << ">> Resultado 1 obtenido.\n";
    
    long long val2 = resultado_futuro_2.get();
    std::cout << ">> Resultado 2 obtenido.\n";

    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> duracion = end - start;

    std::cout << "\n--- RESULTADOS FINALES ---\n";
    std::cout << "Valor 1: " << val1 << "\n";
    std::cout << "Valor 2: " << val2 << "\n";
    std::cout << "Tiempo total: " << duracion.count() << " segundos.\n";

    return 0;
}