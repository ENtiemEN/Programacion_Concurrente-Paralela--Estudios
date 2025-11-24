/*
    Inicio -> 1 -> 3 -> 4 -> Fin -> (espera -> 2
    En este ejemplo, `setTimeout` se mandó antes, Node los puso en la cola de espera. Ejecuta el código sincrónico (1,3,4) y cuando el Main Thread queda libre procesó el callback `setTimeout`
 */

console.log("--- INICIO (Main Thread) ---");

console.log("1. Mandando a leer archivo pesado (simulado 2s)...");

setTimeout(() => {
    console.log(">>2. [CALLBACK] Terminó la lectura del archivo.")
},2000);

console.log("3. El Main Thread NO se bloqueó, sigue trabajando");

// bloque real
const start = Date.now();
while(Date.now() - start < 1000) {
    // Bloque sincrónico de 1 segundo (CPU Bound)
}

console.log("4. Teminé un bloque sincrónico de 1s.");

console.log("--- FIN DEL SCRIPT (Pero el proceso sigue vivo esperando el timeout)")