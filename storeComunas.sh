#!/bin/bash

# Lista de tamaños de matriz
matrix_sizes=(131072 262144 524288 1048576)
#matrix_sizes=(131072)
# Directorio base de las comunas
comunas_dir="../REAL/comunas"

# Limpiar archivo de resultados si ya existe
# > "$resultados_file"

# Recorrer cada comuna
for comuna in "$comunas_dir"/*; do
    [[ -d "$comuna" ]] || continue  # Saltar si no es un directorio

    for matrix_size in "${matrix_sizes[@]}"; do
        dataset_dir="$comuna/$matrix_size/K2T"

        [[ -d "$dataset_dir" ]] || continue  # Saltar si no existe esa resolución

        archivos=("$dataset_dir"/*_overlap_k2t.txt)
        num_archivos=${#archivos[@]}

        for ((i = 0; i < num_archivos; i++)); do
            archivo1="${archivos[$i]}"
            ./storeK2tree "$archivo1"
        done
    done
done

echo "FIN STORE OVERLAPS"
