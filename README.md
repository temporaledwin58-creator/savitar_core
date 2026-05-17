
# ⚡ Savitar Data Engine

Savitar es un motor híbrido (C++ / Python) de análisis y extracción de datos diseñado para procesar archivos masivos (Gigabytes o Terabytes) a velocidades extremas. Utiliza lectura en bloques (Chunks) y la librería RE2 de Google para búsquedas asimétricas sin indexación previa.

Ideal para análisis forense, threat intelligence (procesamiento de filtraciones) y parsing de estructuras binarias complejas.

## 🚀 Características
* **Extrema Velocidad:** Escrito en C++ con paralelismo vía OpenMP. Lee directamente a la velocidad máxima del disco SSD.
* **Memoria Eficiente:** Procesa bases de datos de Terabytes usando solo 1GB de RAM mediante lectura por Chunks.
* **Modo Dios (Asimétrico):** Busca patrones Regex (Correos, Tarjetas, IPs, Crypto, API Keys) de forma simultánea usando el motor de Google RE2.
* **Modo Estructurado:** Parsea archivos binarios estructurados usando un mapa JSON personalizado.


savitar --db leak_masivo.bin --modo-dios --ver 20

savitar --db server_dump.bin --regex "([a-zA-Z0-9._]+@empresa\.com)" --ver 10

savitar --db usuarios.bin --mapa esquema.json --str1 EMAIL "admin@local" --ver 5


Esta herramienta ha sido desarrollada con fines de investigación forense y análisis de seguridad (OSINT/Threat Intel). El usuario es el único responsable de los datos que procesa con ella.


