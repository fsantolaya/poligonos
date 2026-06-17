#!/bin/bash

resultados_file="$HOME/RESULTADOS/resultPoligonos.txt"
export LD_LIBRARY_PATH=$HOME/geos-local/lib:$LD_LIBRARY_PATH

# Lista de tamaños de matriz
matrix_sizes=(131072 262144 524288 1048576)
#matrix_sizes=(131072)


for matrix_size in "${matrix_sizes[@]}"; do
    dataset_dir="../REAL/regiones/$matrix_size"
    k2t_dir="$dataset_dir/K2T"

    # Obtener todos los archivos .txt en el directorio raíz (para exam)
    archivos=("$dataset_dir"/*.txt)
    num_archivos=${#archivos[@]}

    for ((i = 0; i < num_archivos; i++)); do
        for ((j = 0; j < num_archivos; j++)); do
             if [[ $i -eq $j ]]; then
                 continue
             fi

            archivo1="${archivos[$i]}"
            archivo2="${archivos[$j]}"
            # Crear los nombres de los archivos K2T
            nombre1=$(basename "$archivo1" .txt)
            nombre2=$(basename "$archivo2" .txt)
            archivo1_k2t="$k2t_dir/${nombre1}_k2t.kt"
            archivo2_k2t="$k2t_dir/${nombre2}_k2t.kt"

            for relacion in {1..5}; do  # omitimos overlap
                ./exam "$archivo1" "$archivo2" "$relacion" "$matrix_size" >> "$resultados_file"
                ./relTop "$archivo1_k2t" "$archivo2_k2t" "$relacion" "$matrix_size" 1 >> "$resultados_file"
                ./relTop2 "$archivo1_k2t" "$archivo2_k2t" "$relacion" "$matrix_size" 1 >> "$resultados_file"
            done
        done
    done
done

echo "FIN"
