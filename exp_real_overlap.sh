#!/bin/bash

resultados_file="$HOME/RESULTADOS/resultPoligonos.txt"

export LD_LIBRARY_PATH=$HOME/geos-local/lib:$LD_LIBRARY_PATH

# Tamaños de matriz
matrix_sizes=(131072 262144 524288 1048576)

comunas_dir="../REAL/comunas"

# Evita problemas si no hay archivos
shopt -s nullglob

# Recorrer regiones
for comuna in "$comunas_dir"/*; do

    [[ -d "$comuna" ]] || continue

    for matrix_size in "${matrix_sizes[@]}"; do

        comuna_dir="$comuna/$matrix_size"
        k2t_dir="$comuna_dir/K2T"

        [[ -d "$comuna_dir" ]] || continue
        [[ -d "$k2t_dir" ]] || continue

        echo "📂 Procesando: $comuna_dir"

        # Archivos originales (NO overlap)
        originales=("$comuna_dir"/*.txt)

        # Archivos overlap
        overlaps=("$comuna_dir"/*_overlap.txt)

        # Saltar si no hay overlaps
        [[ ${#overlaps[@]} -eq 0 ]] && continue

        for comuna_file in "${originales[@]}"; do

            # Saltar overlaps
            [[ "$comuna_file" == *_overlap.txt ]] && continue

            nombre_comuna=$(basename "$comuna_file" .txt)

            comuna_k2t="${k2t_dir}/${nombre_comuna}_k2t.kt"

            [[ -f "$comuna_k2t" ]] || continue

            # Comparar contra TODOS los overlaps
            for overlap_file in "${overlaps[@]}"; do

                nombre_overlap=$(basename "$overlap_file" .txt)

                overlap_k2t="${k2t_dir}/${nombre_overlap}_k2t.kt"

                [[ -f "$overlap_k2t" ]] || continue

                echo "➤ OVERLAP:"
                echo "   ORIGINAL : $comuna_file"
                echo "   OVERLAP  : $overlap_file"

                # GEOS
                ./exam \
                    "$comuna_file" \
                    "$overlap_file" \
                    0 \
                    "$matrix_size" \
                    >> "$resultados_file"

                # K2T v1
                ./relTop \
                    "$comuna_k2t" \
                    "$overlap_k2t" \
                    0 \
                    "$matrix_size" \
                    1 \
                    >> "$resultados_file"

                # K2T v2
                ./relTop2 \
                    "$comuna_k2t" \
                    "$overlap_k2t" \
                    0 \
                    "$matrix_size" \
                    1 \
                    >> "$resultados_file"

            done
        done

        echo "✅ Finalizado: $comuna_dir"
        echo "-----------------------------------------"

    done
done

echo "🎉 FIN OVERLAP original vs overlaps"