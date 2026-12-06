# Prácticas de Laboratorio de Sistemas Informáticos Industriales (SII)

**Autor:** Andrés Galindo Gordón  
**Matrícula:** 56939

Este es un repositorio que contiene el código C++ de las prácticas de laboratorio para el desarrollo del juego de tenis mediante OpenGL y GLUT.

## Implementaciones

* **Práctica 1 - Entorno Linux:** Configuración del entorno en Linux utilizando Git y CMake. El código inicial requería incluir el código relativo al movimiento de las raquetas mediante el teclado (tanto para el jugador 1 como para el jugador 2), además del movimiento de la esfera.

* **Práctica 2 - Tuberías FIFO:** Se creó un proceso independiente llamado `logger.cpp` trabajando con la creación de tuberías para comunicar procesos independientes. El *logger* se encarga de mostrar por pantalla el recuento de puntos de cada jugador en tiempo real. Además, la partida llega a su fin y se cierran los procesos cuando uno de los jugadores alcanza los 3 puntos.

* **Práctica 3 - Memoria Compartida (`mmap`):** Se ha implementado un proceso que permite que la raqueta izquierda juegue de manera autónoma (`bot.cpp`). Esta IA modificará su movimiento vertical dependiendo de la posición de la pelota relativa al centro de su raqueta, subiendo o bajando en cada caso. Se crea un fichero proyectado en memoria para que tanto el bot como el motor del juego puedan acceder a este, consultar la posición de la pelota y tomar las decisiones correspondientes en cada momento.

* **Práctica 4 - Concurrencia (cliente-servidor, FIFO e hilos):** Se ha separado el programa del tenis en dos procesos independientes, `servidor` y `cliente`, comunicados mediante tuberías con nombre (FIFO):
    - **Servidor** (`servidor.cpp`, `MundoServidor.cpp`): gestiona la lógica del juego (movimiento de la esfera y las raquetas, rebotes y puntuación) y avisa al logger de cada punto. En cada temporización envía al cliente las coordenadas de la pelota y de las raquetas y el marcador por la tubería `tuberia_coords`. Para recibir las teclas del cliente sin bloquear el juego, utiliza un **hilo** (`pthread`) que permanece leyendo la tubería `tuberia_comandos`.
    - **Cliente** (`cliente.cpp`, `MundoCliente.cpp`): lee las coordenadas recibidas del servidor, las dibuja en pantalla y envía al servidor las teclas pulsadas (`w`/`s` para el jugador 1 y `o`/`l` para el jugador 2) por la tubería `tuberia_comandos`. El bot de la práctica 3 se comunica ahora con el cliente mediante memoria compartida, y el logger con el servidor.

