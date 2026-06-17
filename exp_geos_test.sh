#!/bin/bash

resultados_file="$HOME/RESULTADOS/resultPoligonos.txt"
dataset_dir="../REAL/regiones/131072"
export LD_LIBRARY_PATH=$HOME/geos-local/lib:$LD_LIBRARY_PATH

# Obtener todos los archivos .txt en el directorio
archivos=("$dataset_dir"/*.txt)
num_archivos=${#archivos[@]}

# Recorrer todas las combinaciones posibles (sin repeticiones y sin comparar un archivo consigo mismo)
for ((i = 0; i < num_archivos; i++)); do
    for ((j = 0; j < num_archivos; j++)); do
        if [[ $i -eq $j ]]; then
            continue
        fi

        archivo1="${archivos[$i]}"
        archivo2="${archivos[$j]}"

        for relacion in {0..5}; do
           # echo "Comparando $archivo1 vs $archivo2 con relación $relacion"
            ./exam "$archivo1" "$archivo2" "$relacion" 0 >> "$resultados_file"
        done
    done
done

echo "Ejecuciones completadas. Resultados en: $resultados_file"
