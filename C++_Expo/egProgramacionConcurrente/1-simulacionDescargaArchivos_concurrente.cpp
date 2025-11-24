/*
    Nosotros no controlamos el orden exacto, solo lanzamos las tareas. Esto lo decide el Scheduler (Planificador) del Sistema Operativo (Windows) decide quién usa la CPU en cada milisegundo.

    Acá veremos cómo lanzar tareas independientes. Problema(Peligro) -- Race Condition (Condicion de carrera) - Si ambos hilos intentan escribir en la misma variable a la vez, el programa explota o da datos corruptos.
*/
#include <iostream>
#include <thread>       // necesario para std::thread
#include <chrono>       // para simular tiempo (sleep)
#include <vector>
#include <string>

void descargar_archivo(int id_usuario, std::string nombre_archivo) {
    std::cout << "[Hilo " << id_usuario << "] Iniciando descarga de: " << nombre_archivo << "...\n\n";

    for (int i = 0; i <= 5; ++i) {
        std::this_thread::sleep_for(std::chrono::milliseconds(500));

        std::cout << "[Hilo " << id_usuario << "] Progreso: " << i * 20 << "%\n\n";
        
    }

    std::cout << "[Hilo " << id_usuario << "] >> Descarga completa: " << nombre_archivo << "\n\n";
}

int main(){
    std::cout << "-------- MAIN THREAD --------\n";
    std::cout << "CPU lanza (2) threads concurrentes. \n\n";

    //1- Creando hilos
    std::thread hilo1(descargar_archivo,1,"Peliculas_4K.mkv");
    std::thread hilo2(descargar_archivo,2,"Tesis.pdf");

    // hilo1,  hilo2 e hilo main corren "a la vez"
    std::cout << "[Main] threads fueron lanzados. (Main) sigue trabajando...\n\n";

    //2- Sincronización (Join)
    // join() --> le dice al hilo principal "Espera y no termines hasta que el hilo(k) acabe"
    // Si no se hace join, el main termina, mata el proceso y los hilos mueren a mitad de camino.
    if(hilo1.joinable()) hilo1.join();
    if(hilo2.joinable()) hilo2.join();

    std::cout << "-------- FIN DEL PROGRAMA --------\n";
    return 0;
}