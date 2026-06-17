#!/bin/bash

# Directorio donde están los archivos .txt
dataset_dir="../SINTETICOS/262144/K2T"

# Verifica que el directorio exista
if [[ ! -d "$dataset_dir" ]]; then
    echo "No existe el directorio: $dataset_dir"
    exit 1
fi

echo "📂 Procesando: $dataset_dir"

for archivo in "$dataset_dir"/*.txt; do
    [[ -f "$archivo" ]] || continue  # Saltar si no hay archivos

    echo "🔧 Ejecutando storeK2tree sobre $archivo"
    ./storeK2tree "$archivo"
done

echo "✅ FIN STORE SINTETICOS"
