En los años 60 y 70, las computadoras tenían solo un núcleo (**Single Core**). La CPU hacía Time Slicing (fragmentación de tiempo)

- Concurrencia: Composición de tareas independientes. Trata de gestionar muchas cosas a la vez.
- Paralelismo: Ejecución simultánea de tareas. Trata de hacer muchas cosas a la vez (Requiere hardware multicore)

Herramientas `std::thread` (C++11 en adelante):

Antes de C++11 los que se usaba `phtreads` en Linux o `CreatedThread` en Windows.
