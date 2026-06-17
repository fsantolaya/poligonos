#!/bin/bash

# Lista de tamaños de matriz
matrix_sizes=(131072 262144 524288 1048576)
#matrix_sizes=(131072)

# Directorio base de las regiones
regiones_dir="../REAL/regiones"

for matrix_size in "${matrix_sizes[@]}"; do
    dataset_dir="$regiones_dir/$matrix_size/K2T"

    [[ -d "$dataset_dir" ]] || continue

    echo "📂 Procesando: $dataset_dir"

    for archivo in "$dataset_dir"/*.txt; do
        [[ -f "$archivo" ]] || continue  # Saltar si no hay archivos

        echo "🔧 Ejecutando storeK2tree sobre $archivo"
        ./storeK2tree "$archivo"
    done
done

echo "✅ FIN STORE REGIONES"
