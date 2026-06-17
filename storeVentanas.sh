#!/bin/bash

# Lista de tamaños de matriz
matrix_sizes=(131072 262144 524288 1048576)
# matrix_sizes=(131072)

# Directorio base de las comunas
comunas_dir="../REAL/comunas"

# Para que si no hay match, el array quede vacío
shopt -s nullglob

# Recorrer cada comuna
for comuna in "$comunas_dir"/*; do
    [[ -d "$comuna" ]] || continue

    for matrix_size in "${matrix_sizes[@]}"; do
        dataset_dir="$comuna/$matrix_size/K2T"

        [[ -d "$dataset_dir" ]] || continue

        # SOLO archivos *_overlap_k2t.txt
        archivos=("$dataset_dir"/*_overlap_k2t.txt)
        num_archivos=${#archivos[@]}

        # Saltar si no hay archivos
        [[ $num_archivos -eq 0 ]] && continue

        echo "📂 Procesando: $dataset_dir"

        for ((i = 0; i < num_archivos; i++)); do
            archivo1="${archivos[$i]}"

            echo "➤ Ejecutando storeK2tree con: $archivo1"
            ./storeK2tree "$archivo1"
        done

        echo "✅ Finalizado: $dataset_dir"
        echo "--------------------------------------"
    done
done

echo "🎉 FIN STORE OVERLAPS"