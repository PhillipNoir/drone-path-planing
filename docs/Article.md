<style>
  body {
    font-family: 'Segoe UI', Roboto, Helvetica, Arial, sans-serif;
    color: #333;
    line-height: 1.6;
    text-align: justify;
  }
  h1 {
    font-family: 'Georgia', serif;
    color: #2c3e50;
    text-align: center;
    font-size: 2.8em;
    margin-bottom: 0px;
  }
  .subtitle {
    text-align: center;
    font-size: 1.2em;
    color: #7f8c8d;
    font-style: italic;
    margin-top: 5px;
    margin-bottom: 20px;
  }
  .author {
    text-align: center;
    font-weight: bold;
    color: #e74c3c;
    text-transform: uppercase;
    letter-spacing: 1px;
    margin-bottom: 40px;
  }
  .abstract {
    background-color: #f8f9fa;
    border-left: 5px solid #e74c3c;
    padding: 15px 20px;
    margin: 20px 0 40px 0;
    font-style: italic;
    box-shadow: 2px 2px 5px rgba(0,0,0,0.05);
  }
  h2 {
    font-family: 'Georgia', serif;
    color: #2980b9;
    border-bottom: 2px solid #bdc3c7;
    padding-bottom: 5px;
    margin-top: 40px;
  }
  .dropcap {
    float: left;
    font-size: 4em;
    line-height: 0.8;
    padding-top: 4px;
    padding-right: 8px;
    padding-left: 3px;
    color: #e74c3c;
    font-family: 'Georgia', serif;
  }
  img {
    display: block;
    margin: 30px auto 10px auto;
    border-radius: 8px;
    box-shadow: 0 6px 12px rgba(0,0,0,0.15);
    max-width: 90%;
  }
  .caption {
    text-align: center;
    font-size: 0.85em;
    color: #7f8c8d;
    margin-bottom: 30px;
  }
  .references {
    font-size: 0.85em;
    line-height: 1.4;
  }
</style>

<h1>El Laberinto Invisible</h1>
<div class="subtitle">Enseñando a un Dron a Sobrevivir Cuando el Plan Falla</div>
<div class="author">Por: Sergio Felipe Gonzalez Cruz y Fernando Antonio Sosa Menchaca</div>

<div class="abstract">
<strong>Resumen:</strong> La navegación autónoma es uno de los mayores retos de la robótica moderna. Cuando un dron debe inspeccionar un área crítica, no basta con moverse al azar; necesita una ruta matemáticamente eficiente. En este artículo se explora la solución a un problema de cobertura espacial en una cuadrícula estricta de 100×100 unidades. Para lograrlo, fusionamos dos conceptos fascinantes de la computación: los Sistemas-L, un modelo matemático inspirado en el crecimiento de las plantas que genera secuencias de movimiento complejas y automáticas, y el Backtracking (Vuelta atrás), un algoritmo de inteligencia artificial que actúa como un botón de "deshacer", permitiendo al dron corregir su rumbo cuando está a punto de chocar o quedarse atrapado. A través de un análisis experimental riguroso en C++, evaluaremos cómo esta combinación permite trazar rutas continuas y evitar recorridos redundantes.
</div>

<h2>Introducción</h2>

<span class="dropcap">I</span>magina que eres un dron de inspección desplegado en el centro de un inmenso campo agrícola o un complejo industrial. Tu misión es mapear la mayor cantidad de terreno posible. No tienes un piloto humano que te guíe con un control remoto; debes tomar tus propias decisiones basándote en código puro. Pero hay un par de reglas físicas inquebrantables: estás confinado a un perímetro invisible de 100×100 metros, tu energía es limitada, y volar más de dos veces sobre la misma línea exacta de aire es un desperdicio inaceptable que abortará tu misión.

¿Cómo diseñas un cerebro digital capaz de sobrevivir a este reto?

La respuesta en la ingeniería algorítmica suele dividirse en dos partes: la creatividad y la supervivencia.

Para la creatividad, tomamos prestada una idea de la biología. En 1968, el biólogo Aristid Lindenmayer inventó los Sistemas-L, una gramática matemática diseñada originalmente para simular cómo crecen las ramas de los árboles. En nuestro dron, usamos este "ADN digital" para generar trayectorias geométricas masivas a partir de instrucciones simples. Le damos al dron un alfabeto básico (avanza, retrocede, gira 45 o 90 grados) y el Sistema-L se encarga de multiplicar estas órdenes miles de veces para intentar cubrir todo el terreno posible.

Pero la naturaleza es caótica. Eventualmente, seguir un patrón de crecimiento ciego hará que el dron se estrelle contra el límite del perímetro o se enrede en un callejón sin salida de su propia creación.

Aquí es donde entra la supervivencia: el Backtracking. En lugar de rendirse y colapsar cuando una instrucción lleva al dron a romper una regla, este algoritmo le otorga una "memoria a corto plazo". El Backtracking explora el futuro inmediato; si detecta que el siguiente movimiento es un error fatal, poda esa línea temporal, regresa mágicamente al último lugar donde estaba a salvo, e intenta una maniobra evasiva. Todo esto ocurre en milisegundos, en el silencio de los procesadores, garantizando que el vuelo físico nunca se interrumpa [cite: 69-75].

En las siguientes secciones, desarmaremos este cerebro digital. Veremos cómo tres códigos genéticos distintos (tres Sistemas-L) compitieron en nuestro entorno de simulación, y analizaremos los datos duros para descubrir cuál llevó la máquina al límite de su capacidad computacional.

<h2>Descripción del Problema y Metodología</h2>
<span class="dropcap">E</span>l Escenario de Vuelo y las Leyes de la Física Digital
El problema plantea un escenario de robótica autónoma estandarizado pero implacable. Un dron de inspección se despliega exactamente en las coordenadas (50,50), apuntando su vector de movimiento hacia el Este, es decir, a 0∘ . Su misión es navegar dentro de un espacio aéreo estrictamente confinado a un cuadrante de 100×100 unidades .  

Cada instrucción de avance que recibe el dron equivale rígidamente a 1 unidad métrica de distancia . Sin embargo, para que el vuelo sea considerado válido y la misión no sea abortada, el dron debe someterse a cuatro leyes fundamentales en tiempo real:  

    Confinamiento Espacial: La trayectoria jamás debe cruzar los límites perimetrales del tablero de 100×100 .  

    Eficiencia de Barrido: Para evitar el desgaste energético redundante, ningún segmento del aire puede ser transitado más de dos veces (contabilizando de forma idéntica los recorridos de ida y de vuelta) .  

    Conectividad Continua: El dron no tiene permitido realizar saltos o discontinuidades; el trazo debe ser fluido y constante .  

    Recuperación Inteligente (Backtracking): Si la máquina detecta que su siguiente instrucción provocará una violación de las tres reglas anteriores, no debe fallar catastróficamente; debe utilizar un motor lógico para retroceder al último estado consistente y probar una alternativa de evasión .  

<h2>Metodología de Solución</h2>
<span class="dropcap">P</span>ara dotar al dron de este comportamiento, prescindimos de scripts de alto nivel y diseñamos un motor nativo y modular en C++ centrado en el rendimiento y la gestión de memoria. La arquitectura divide el problema en tres inteligencias cooperativas:

    El Generador (Sistemas-L): Actúa como el planificador maestro. Partiendo de un axioma inicial estricto ('A') , aplica reglas de producción gramatical durante varias iteraciones para generar una cadena de comandos de vuelo de forma masiva y procedural .  

    El Intérprete Físico (Tortuga Gráfica): Funciona como el hardware virtual del dron. Traduce el alfabeto de la cadena en movimientos geométricos reales: avanzar, retroceder, o aplicar rotaciones angulares de 45∘ y 90∘ . Además, audita internamente su propio estado (posición y memoria de segmentos cruzados).  

    El Motor de Supervivencia (Backtracking): Es el sistema de seguridad. Explora el árbol de decisiones creado por el Sistema-L. Cuando el intérprete físico advierte que un segmento está saturado (ha alcanzado sus dos recorridos permitidos) o que se aproxima al vacío fuera del límite de 100×100, el motor de Backtracking poda esa rama del futuro, restaura las variables de estado del dron en la memoria temporal y ejecuta maniobras de emergencia .  

Para validar empíricamente la robustez de este diseño, la metodología exigió un banco de pruebas de 450 ejecuciones totales . Se evaluaron tres códigos genéticos distintos (Sistemas-L) a lo largo de cinco niveles de complejidad (iteraciones), promediando las métricas temporales sobre 30 corridas independientes por cada configuración .

<h2>Diseño de los Sistemas-L: Tres Códigos Genéticos para un Dron</h2>

<span class="dropcap">P</span>ara que el dron pueda navegar de forma autónoma, necesita un conjunto de instrucciones de crecimiento. En los Sistemas-L, el viaje siempre comienza con una "semilla" matemática llamada axioma; por restricciones de diseño, nuestro axioma inicial siempre es la orden de avanzar (el símbolo 'A') .  

A partir de esta semilla, diseñamos tres configuraciones de reglas de producción (mutaciones) que se aplican iteración tras iteración. Cada sistema utiliza al menos cuatro comandos del alfabeto permitido  y tiene un objetivo estratégico distinto.  

Sistema 1: Exploración Ortogonal

Diseñado para trazar patrones de cobertura basados en ángulos rectos.
    Alfabeto utilizado: A, C, D, E

    Axioma: A

    Reglas de Producción:

        A → ACADA (fuerza un movimiento de avance creando una base en zigzag ortogonal)

        C → EC (inyecta una rotación de 45° previa a ciertos giros de 90° para romper la simetría perfecta)

Al haber un crecimiento lineal moderado, se generan patrones de cobertura que se extienden de manera controlada sin saturar inmediatamente la memoria disponible.
 
Sistema 2: Dispersión Angular

Orientado a la expansión direccional rápida introduciendo elementos de auto-saturación.

    Alfabeto utilizado: A, B, E, F

    Axioma: A

    Reglas de Producción:

        A → AEAFA (Avanza, Gira izquierda, Avanza, Gira derecha, Avanza)

        E → BE (obliga al dron a dar un paso en retroceso antes de girar a la izquierda, induciendo choques controlados en el historial de trayectorias)

Estrategia: El componente 'B' fuerza al dron a caminar sobre sus propios pasos de forma prematura, saturando el área rápidamente.

Sistema 3: Aproximación híbrida

El código genético de máxima densidad, creado como una prueba de estrés masiva.

    Alfabeto utilizado: A, C, D, E, F

    Axioma: A

    Reglas de Producción:

        A → ACAFA (Avanza, Gira 90∘, Avanza, Gira 45∘, Avanza)

        C → DAE

<img src="build/CMakeFiles/drone_paths_neon.png" alt="Trayectoria S3">
<div class="caption"><strong>Figura 1.</strong> Visualización de la trayectoria del Sistema-L (S3) sufriendo colisiones auto-inducidas en el centro del cuadrante.</div>

<h2>Resultados y Discusión</h2>

<span class="dropcap">A</span> l llevar las iteraciones al Nivel 5 y trazar las coordenadas matemáticas validadas, la dinámica de los algoritmos de búsqueda evidenció comportamientos radicalmente distintos a la teoría pura.

En el sistema S1_Ortogonal, obtenemos una longitud válida de 485 segmentos, colapsando por redundancia interna.

En el sistema S2_Angular, obtenemos una longitud válida de 187 segmentos, siendo interrumpido por colisión fronteriza.

En el sistema S3_Híbrido, obtenemos una longitud válida de 485 segmentos, siendo interrumpido por colisión fronteriza.

El Fracaso del Código "Seguro": El Sistema 1 (Cyan), al carecer de suficientes instrucciones abruptas de escape, terminó acorralándose a sí mismo en una densa malla geométrica en el centro del cuadrante. Permaneció girando en un espacio reducido hasta que consumió el máximo de dos visitas por segmento y el Backtracking se quedó sin ramas válidas que explorar.

La Tragedia de la Expansión Rápida: El Sistema 2 (Magenta) demostró ser demasiado veloz para su propio bien. Su naturaleza angular proyectiva lo disparó en una diagonal casi directa hacia el norte. Chocó irremediablemente contra la pared delimitante de Y=100 a los 187 movimientos, interrumpiendo abruptamente su misión.

El Triunfo del Backtracking (Sistema 3): La revelación algorítmica más importante ocurrió con el código de máxima densidad (Verde). Debido a que sus propias reglas híbridas inyectaban colisiones deliberadas y retrocesos, el motor de Backtracking se activó de forma constante. Lejos de detenerse, esta intervención exhaustiva actuó como un mecanismo evolutivo: obligó a la máquina a podar los callejones sin salida y buscar ramificaciones creativas. Gracias a esta constante corrección de errores, el S3 logró escapar del centro y explorar masivamente la mitad superior del terreno, equilibrando densidad y expansión.

<h2>Conclusiones y Perspectiva Crítica</h2>

<span class="dropcap">L</span>a implementación confirma que la combinación de Sistemas-L y Backtracking es funcional para modelar trayectorias y garantizar la validación continua de restricciones espaciales en entornos discretos. Dividir la arquitectura en motores (Generador, Intérprete y Validador) permitió resolver un problema de navegación con un alto grado de rigor algorítmico.

Sin embargo, desde una perspectiva crítica, este enfoque clásico presenta limitaciones para su escalabilidad comercial. El algoritmo de Backtracking posee una complejidad temporal que tiende a lo exponencial cuando se analizan cadenas inmensas de fallos. Además, las gramáticas formales generan rutas rígidas incapaces de evadir obstáculos dinámicos en tiempo real. Para superar estas barreras, la industria prefiere alternativas modernas como MPPI (Model Predictive Path Integral) o métodos de Optimización de Trayectorias continuas. No obstante, dominar estos motores lógicos fundamentales sigue siendo el paso indispensable en el camino de la ingeniería para desarrollar los sistemas autónomos del mañana. 

<h2>Referencias</h2>

<div class="references">

    Bäckström, C., & Jonsson, P. (2017). Limits of Backtracking Search. Journal of Artificial Intelligence Research (JAIR), 60, 595-638.  <br><br>

    Chen, Y., et al. (2025). AERO-MPPI: Model Predictive Path Integral para Navegación Autónoma en Entornos 3D Complejos. National University of Singapore. arXiv:2509.17340.  <br><br>

    Ford, M., & Kumar, R. (2024). Analysis of Backtracking A* for Resource Constrained Shortest Path Problems. Ohio State University / NSF.  <br><br>

    Kawarabayashi, K., et al. (2026). Avances en Búsqueda Informada en Grafos Reales. Springer Nature. DOI: 10.1007/s10846-026-02384-y.  

    Krupke, D. (2023). Near-Optimal Coverage Path Planning with Turn Costs. arXiv:2310.20340.  <br><br>

    Liu, H., et al. (2026). Trajectory Optimization para Planificación Continua con Restricciones Dinámicas. PLoS ONE. DOI: 10.1371/journal.pone.0340394.  <br><br>

    Wakode, S., & Sinha, A. (2024). Space Filling Curves for Coverage Path Planning. IIT Bombay. arXiv:2209.01426v2.  <br><br>
    </div>