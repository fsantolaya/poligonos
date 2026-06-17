#!/bin/bash

resultados_file="$HOME/RESULTADOS/resultPoligonos.txt"
export LD_LIBRARY_PATH=$HOME/geos-local/lib:$LD_LIBRARY_PATH

# Lista de tamaños de matriz
matrix_sizes=(131072 262144 524288 1048576)

# Directorio base de las comunas
comunas_dir="../REAL/comunas"

# Limpiar archivo de resultados si ya existe
# > "$resultados_file"

for comuna in "$comunas_dir"/*; do
    [[ -d "$comuna" ]] || continue  # Saltar si no es un directorio

    for matrix_size in "${matrix_sizes[@]}"; do
        dataset_dir="$comuna/$matrix_size"
        k2t_dir="$dataset_dir/K2T"

        [[ -d "$dataset_dir" ]] || continue

        archivos=("$dataset_dir"/*.txt)

        for archivo in "${archivos[@]}"; do
            nombre=$(basename "$archivo" .txt)
            archivo_k2t="$k2t_dir/${nombre}_k2t.kt"

            for relacion in 1 4; do  # disjoint y equals
                ./exam "$archivo" "$archivo" "$relacion" "$matrix_size" >> "$resultados_file"
                ./relTop "$archivo_k2t" "$archivo_k2t" "$relacion" "$matrix_size" 1 >> "$resultados_file"
                ./relTop2 "$archivo_k2t" "$archivo_k2t" "$relacion" "$matrix_size" 1 >> "$resultados_file"
            done
        done
    done
done

echo "✅  FIN EQUALS DISJOINT"
