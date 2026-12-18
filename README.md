Elija un tema y una pregunta sencilla que pueda contestar con datos. Escriba un programa en C++ que organice los datos, calcule al menos un resultado útil y genere al menos cinco gráficas distintas con Matplot++. Cada gráfica debe mostrar algo diferente de los datos. Rotule las gráficas y explique en pocas líneas qué encontró. Puede usar binarios precompilados de Matplot++ compatibles con su entorno; no tiene que compilar la biblioteca desde el código fuente. No se requieren clases ni una interfaz gráfica propia.

Entrega: suba un ZIP con el código fuente, los datos que utilizó (si están en un archivo), las imágenes o capturas de las gráficas y un README breve con instrucciones para compilar y ejecutar y su conclusión. En el README, indique el nombre y el enlace de cada fuente de datos. Si usted recolectó o generó los datos, explique brevemente cómo lo hizo.

Rúbrica (100 puntos): funcionamiento del programa y manejo básico de los datos, 40; cinco gráficas distintas, pertinentes y legibles con Matplot++, 30; organización del código y uso de funciones, 20; entrega e interpretación del resultado, 10.

# Pregunta
Generando valores de funciones utilizando el metodo de Runge-Kutta. La funcion que estamos tratando de predecir se llamara $f$, y la funcion que utiliza Runge-Kutta se denotara $\text{rk}_n$ donde $n$ denota que version de Runge-Kutta es. Estariamos evaluando:

1. Los errores entre $f$ y $\text{rk}_n$, despues de $x$ iteraciones. (Solo vamos a ver 3 diferentes)
2. Cuan rapido cada version puede generar los valores.
3. Errores entre las versiones de $\text{rk}_n$ con diferentes valores de $\Delta t$.
# Que es Runge-Kutta
Es un metodo mas avanzado para aproximar linealmente, tipicamente usado en librerias de fisica para mejor aproximar calculos de cuerpos rigidos. La primera version de Runge-Kutta es una aproximacion linear estandar que verias en una clase de Calculo 1:
$$
\text{rk}_{1}(t)=(t+\Delta t, f(t)+f'(t)\Delta t)
$$
La diferencia entre de Runge-Kutta es mas obvia con la segunda iteracion. La idea principal de Runge-Kutta es aproximar utilizando la derivada de puntos entre medios, porque ofrecen un camino un poco mas similar a lo que hubiesen tomado. De esta manera, podemos reducir la cantidad de muestras que utilizamos, y podemos aumentar nuestro $\Delta t$ sin problemas, que es util cuando un $\Delta t$ para cuando necesitamos pocas calculaciones para mejor rendimientos por, como ejemplo, el $\Delta t$ pertenece a el fps de un video juego:
$$
    \text{rk}_{2}(t)=(t+\Delta t,f(t)+f'(t + \frac{\Delta t}{2})\Delta t)
$$
El metodo de Runge-Kutta, tambien se puede ver como cojiendo el "average" de las sumas de la derivada en varios $\Delta t$. Esto se hace mas obvio cuando vemos el proximo. El ultimo que vamos a ver es $\text{rk}_4$ que lo veo discutido mucho en espacios de simulaciones de fisica, como el metodo preferido. [El siguiente snippet esta cojido de wikipedia](https://en.wikipedia.org/wiki/Runge%E2%80%93Kutta_methods).
$$
    \text{rk}_4(t)=(t+\Delta t,f(t)+\frac{\Delta t}{6}(k_1 + 2k_2+ 2k_3+k_4)) \\
\begin{matrix}
    \\
    k_1=f'(t) \\ \\
    k_2=f'(t+k_1\frac{\Delta t}{2}) \\ \\
    k_3=f'(t+k_2\frac{\Delta t}{2}) \\ \\
    k_4 = f(t+k_3\Delta t)
\end{matrix}
$$
Es importante notar que $f(t)$ es nuestro valor inicial, y tipicamente cuando utilizamos Runge-Kutta, es porque no sabemos realmente el valor de $f(t)$, pero si sabemos como va a cambiar con el tiempo (usualmente porque tiene una ecuacion diferencial asociado).
# Como Compilar
Necesitas CMake 3.24 o mayor y C++17 para compilar. Los pasos para compilar son:
``` bash
cmake -B build
cd build
cmake --build . --parallel
```
Deberia haber un ejecutable llamado `runge_kutta.exe`. Otra altenativa es usar `./comp.bat` que compila y corre el programa. 
# Como usar el programa
El `runge_kutta` puede ser corrido con argumentos. 
1. Primer argumento es cuantas muestras usar en el metodo de Runge-Kutta. Por si solo, utiliza 15 muestras. Lo puedes correr como `runge_kutta 5`.
2. Segundo argumento es el dominio maximo. Por si solo el dominio es $[0,2\pi]$, y el dominio maximo es $[0, 50\pi]$ Lo puedes correr como `runge_kutta 15 14`.