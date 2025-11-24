/*
    Node.js ejecuta JavaScript en un solo hilo (event loop). Pero gracias a `worker_threads`, puedes crear múltiples hilos paralelos para tareas *CPU-bound*
*/

const { rejects } = require('node:assert');
const { Worker, isMainThread, parentPort, workerData } = require('node:worker_threads');

if (isMainThread) {
    // -- Esto es el hilo pricipal (MAIN)
    console.log(`[Main] Proceso ID: ${process.pid}`);
    console.log("[Main] Voy a lanzar dos workers para tareas pesadas");

    // Función helper para lanzar workers como un `future` o `std::async` (como en C++)
    function lanzarWorker(nombre, numero) {
        return new Promise((resolve, reject) => {
            // __filename hace que el worker ejecute ESTE MISMO ARCHIVO
            const worker = new Worker(__filename, {
                workerData: { nombre, numero } // Datos que pasamos al worker
            });

            worker.on('message', (result) => {
                resolve(result);    // Equivalente a future.get() (pero asincrónico)
            });
            worker.on('message', reject),
            worker.on('exit', (code) => {
                if (code !== 0) reject(new Error(`Worker paró con exit code ${code}`));
            });
        });
    }

    // lanzamos dos hilos (workers) en PARALELO
    const start = performance.now();
    
    const promesa1 = lanzarWorker("Worker-A", 40);
    const promesa2 = lanzarWorker("Worker-B", 42);

    console.log("[Main] Workers lanzados. Yo sigo libre para antender peticiones http...");

    // Esperamos resultados (como await future.get())
    Promise.all([promesa1, promesa2]).then((resultados) => {
        const end = performance.now();
        console.log("\n---- RESULTADOS ----");
        console.log(`Resultado A: ${resultados[0]}`);
        console.log(`Resultado B: ${resultados[1]}`);
        console.log(`Tiempo Total: ${(end - start).toFixed(2)}ms`);
    }).catch(err => console.error(err));
} else {
    // -- Código que corre en los workers ---
    // Otra instancia de V8 corriendo en otro hilo del SO

    const { nombre, numero } = workerData;

    // Función pesada (Fibonacci recursivo - Ineficiente)
    function fibonnaci(n) {
        if (n<2) return 1;
        return fibonnaci(n-1) + fibonnaci(n-2);
    }

    console.log(`    [${nombre}] Calculando Fib(${numero})...`);

    const resultado = fibonnaci(numero);

    console.log(`    [${nombre}] Terminé.`);

    // Enviamos el resultado de vuelta al Main (copia de memoria)
    parentPort.postMessage(resultado);
}

