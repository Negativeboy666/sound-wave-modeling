# Simulación Acústica 2D mediante el Método FDTD



Simulador numérico en lenguaje **C** para modelar la propagación, reflexión, difracción e interferencia de ondas acústicas en una malla bidimensional (2D) utilizando el método de diferencias finitas en el dominio del tiempo (**FDTD**), con registro de amplitud en un sensor virtual y generación automática de animación GIF mediante Python.



## Autor y Contacto



* **Autor:** Francisco Santana González (`Negativeboy666`)
* **Asistencia Tecnica:** Gemini(Google)

* **Contacto:** `paco.puma@comunidad.unam.mx`



## Licencia



Este proyecto se distribuye bajo la licencia **GPL-3.0**. Consulta el archivo `LICENSE` en el repositorio para conocer los términos completos de uso, modificación y distribución.



---



## Introducción



El estudio de la propagación de ondas en medios con obstáculos es fundamental en acústica, física aplicada e ingeniería. Resolver analíticamente la ecuación de onda en dominios con geometrías irregulares o múltiples reflexiones suele ser complejo, por lo que los métodos numéricos en malla resultan una herramienta clave en modelado y simulación.



Este proyecto implementa una simulación acústica 2D basada en **FDTD** (*Finite-Difference Time-Domain*) sobre un dominio de `300 x 200` celdas, donde una fuente de onda plana armónica interactúa con una superficie plana rígida y un obstáculo triangular, mientras un sensor virtual registra la amplitud de la onda a lo largo del tiempo.



---



## Metodología



1. **Modelo físico:** Se parte de la ecuación de onda bidimensional en el dominio del tiempo para describir la perturbación acústica `u(x, y, t)` en el medio (`CELL_AIR`):



   `d²u / dt² = c² * (d²u / dx² + d²u / dy²)`



2. **Discretización espacio-temporal:** El espacio se discretiza en una cuadrícula uniforme de `300` celdas en `x` por `200` celdas en `y`, avanzando en pasos discretos de tiempo `t` mediante esquemas explícitos en diferencias finitas centradas.

3. **Condición de estabilidad:** Se emplea un número de Courant de `0.5`, valor que respeta el límite de estabilidad para esquemas FDTD explícitos en 2D:



   `C <= 1 / sqrt(2) ≈ 0.7071`



4. **Condiciones de frontera y obstáculos:**

   * **Obstáculos rígidos (`CELL_WALL`):** Se modelan una pared plana y un obstáculo triangular donde el campo se fija en cero dentro de la geometría, provocando reflexión y difracción del frente de onda.

   * **Bordes del dominio:** Se aplica una condición de frontera absorbente de primer orden en el perímetro exterior para reducir reflexiones espurias en los límites de la malla.

5. **Fuente y medición:** Una fuente armónica genera un frente de onda plano con rampa de entrada suave al inicio de la simulación, y un sensor virtual ubicado en `(220, 100)` almacena la serie temporal `step,amplitude` en `output/sensor_data.csv`.



---



## Implementación



El proyecto está organizado de forma modular:



```text

sound-wave-modeling/

├── include/

│   └── sim.h           # Definiciones de grilla, estructuras (Sim2D) y prototipos

├── src/

│   ├── main.c          # Configuración del escenario, bucle temporal, CSV/PPM y lanzamiento del GIF

│   └── sim.c           # Núcleo FDTD, geometrías (pared plana y triángulo) y exportación PPM

├── output/

│   ├── sensor_data.csv # Serie temporal de amplitud en el sensor virtual

│   └── frame_*.ppm     # Cuadros intermedios de la simulación

├── make_animation.py   # Script en Python para escalar cuadros y generar output/wave_simulation.gif

└── README.md

```



* **`include/sim.h` y `src/sim.c`:** Reservan la memoria de los arreglos (`u_prev`, `u_curr`, `u_next` y `mask`), construyen la pared plana y el triángulo, avanzan cada paso de tiempo y exportan los cuadros en formato `PPM` (`P6`).

* **`src/main.c`:** Inicializa la simulación (`WIDTH = 300`, `HEIGHT = 200`, `STEPS = 600`, Courant `0.5`), registra los valores del sensor en `output/sensor_data.csv`, guarda cuadros periódicos y, al finalizar, invoca `make_animation.py` para abrir `output/wave_simulation.gif`.

* **`make_animation.py`:** Lee los archivos `output/frame_*.ppm`, los reescala con interpolación `NEAREST`, marca la posición del sensor y arma la animación GIF.



---



## Instalación y ejecución



### Requisitos



* Compilador `gcc` con soporte para librería matemática (`-lm`).

* `python3` con la librería **Pillow** (`PIL`) instalada (por ejemplo, mediante `sudo apt install python3-pil` o `pip install pillow`).

* Entorno Linux / macOS / WSL (la apertura automática del GIF mediante `cmd.exe` está pensada para WSL en Windows).



### Clonación, compilación y ejecución



Clona el repositorio y entra en la carpeta raíz del proyecto:



```bash

git clone https://github.com/Negativeboy666/sound-wave-modeling.git

cd sound-wave-modeling

```



Crea el directorio de salida, compila el código y ejecuta la simulación:



```bash

mkdir -p output

gcc -O3 -Wall -Wextra -Iinclude src/sim.c src/main.c -o wave_sim -lm && ./wave_sim

```



Si utilizas un entorno virtual en `.venv` y deseas generar la animación manualmente:



```bash

source .venv/bin/activate

python make_animation.py

```



---



## Pruebas



Durante el desarrollo se realizaron las siguientes verificaciones:



* **Compilación limpia:** Se compiló el código en C con las banderas `-O3 -Wall -Wextra` sin advertencias ni errores.

* **Verificación de rutas y estructura:** Se validó la ejecución desde la raíz del repositorio `sound-wave-modeling` y la escritura correcta en `output/`.

* **Integridad de salidas:** Se comprobó la generación del archivo `output/sensor_data.csv` con encabezados `step,amplitude`, la creación periódica de cuadros `output/frame_*.ppm` y la construcción de `output/wave_simulation.gif` mediante `make_animation.py`.

* **Estabilidad numérica:** Se probó la corrida completa con número de Courant `0.5` para verificar que la amplitud se mantenga acotada sin divergencias numéricas.



---



## Resultados



* **Visualización de la propagación:** La animación `output/wave_simulation.gif` permite observar el avance del frente de onda plano, su rebote contra la superficie plana, la interacción y difracción alrededor del obstáculo triangular y el paso de las ondas por la ubicación del sensor.

* **Registro cuantitativo:** El archivo `output/sensor_data.csv` captura la evolución temporal de la amplitud en `(220, 100)`, mostrando el tramo inicial en reposo previo al arribo de la onda y las variaciones posteriores producto de la superposición de frentes directos y reflejados/difractados.

<img width="900" height="600" alt="wave_simulation" src="https://github.com/user-attachments/assets/90344863-9634-4ae9-8719-21f3a10243ac" />





---



## Conclusiones



La simulación acústica 2D mediante el método FDTD permitió observar de forma clara cómo una onda plana armónica se propaga sobre una malla discretizada y cómo su comportamiento cambia al interactuar con geometrías rígidas como una superficie plana y un obstáculo triangular.



El uso de un número de Courant de `0.5` mantuvo la estabilidad numérica durante toda la ejecución de `600` pasos, evitando explosiones o comportamientos artificiales en la malla. Asimismo, la combinación de fronteras absorbentes en los bordes exteriores y celdas rígidas en los obstáculos permitió apreciar reflexiones, difracción y zonas de interferencia sin que el dominio quedara saturado de rebotes espurios.



Registrar la amplitud en el sensor virtual ubicado en `(220, 100)` dentro de `output/sensor_data.csv`, junto con la generación automática de cuadros y de la animación en `output/wave_simulation.gif`, facilitó contrastar lo que ocurre visualmente en el espacio con la evolución temporal de la señal. Este flujo automatizado hace que el modelo sea práctico para experimentar con distintas posiciones de obstáculos, frecuencias o sensores en un entorno de modelado y simulación.



---



## Bibliografía



* Taflove, A., & Hagness, S. C. (2005). *Computational Electrodynamics: The Finite-Difference Time-Domain Method* (3rd ed.). Artech House.

* LeVeque, R. J. (2007). *Finite Difference Methods for Ordinary and Partial Differential Equations: Steady-State and Time-Dependent Problems*. SIAM.

* Morse, P. M., & Ingard, K. U. (1986). *Theoretical Acoustics*. Princeton University Press.

* Courant, R., Friedrichs, K., & Lewy, H. (1928). Über die partiellen Differenzengleichungen der mathematischen Physik. *Mathematische Annalen*, 100(1), 32–74.
