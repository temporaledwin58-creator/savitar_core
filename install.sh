#!/bin/bash

echo "🚀 Iniciando instalación de Savitar Data Engine..."

# 1. Verificar dependencias
echo "[*] Instalando dependencias necesarias (g++, libre2-dev)..."
sudo apt-get update
sudo apt-get install -y g++ libre2-dev python3

# 2. Compilar el motor C++
echo "[*] Compilando el motor de alto rendimiento (C++)..."
g++ -O3 -shared -fPIC -fopenmp savitar_core.cpp -o savitar_core.so -lre2

if [ $? -ne 0 ]; then
    echo "❌ Error en la compilación. Abortando."
    exit 1
fi

# 3. Mover a /opt/
echo "[*] Instalando binarios en /opt/savitar..."
sudo mkdir -p /opt/savitar
sudo cp savitar_core.so /opt/savitar/
sudo cp savitar.py /opt/savitar/savitar
sudo chmod +x /opt/savitar/savitar

# 4. Crear enlace simbólico
echo "[*] Creando comando global..."
sudo ln -sf /opt/savitar/savitar /usr/local/bin/savitar

# Limpieza del binario local
rm savitar_core.so

echo "✅ ¡Instalación exitosa! Ejecuta 'savitar --help' para comenzar."
