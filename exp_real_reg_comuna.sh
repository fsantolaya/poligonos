#!/bin/bash

resultados_file="$HOME/RESULTADOS/resultPoligonos.txt"
export LD_LIBRARY_PATH=$HOME/geos-local/lib:$LD_LIBRARY_PATH

# Lista de tamaños de matriz
matrix_sizes=(131072 262144 524288 1048576)

# Lista de regiones que quieres procesar
regiones=("Atacama" "Coquimbo" "Los_Rios" "Valparaiso" "Libertador_Bernardo_OHiggins" "Metropolitana" "Araucania" "Maule")

for region in "${regiones[@]}"; do
    for matrix_size in "${matrix_sizes[@]}"; do
        region_dir="../REAL/regiones/$matrix_size"
        comuna_dir="../REAL/comunas/$region/$matrix_size"
        region_k2t_dir="$region_dir/K2T"
        comuna_k2t_dir="$comuna_dir/K2T"

        # Verificación de existencia de directorios
        [[ -d "$region_dir" ]] || { echo "⛔ No existe $region_dir"; continue; }
        [[ -d "$comuna_dir" ]] || { echo "⛔ No existe $comuna_dir"; continue; }

        # Buscar archivo de región que contenga el nombre de la región actual
        regiones_txt=($(find "$region_dir" -maxdepth 1 -type f -name "*${region}*.txt"))
        comunas_txt=("$comuna_dir"/*.txt)

        if [ ${#regiones_txt[@]} -eq 0 ]; then
            echo "⚠️  No se encontraron archivos de región '${region}' en $region_dir"
            continue
        fi
        if [ ${#comunas_txt[@]} -eq 0 ]; then
            echo "⚠️  No se encontraron comunas en $comuna_dir"
            continue
        fi

        for region_file in "${regiones_txt[@]}"; do
            nombre_region=$(basename "$region_file" .txt)
            region_k2t="$region_k2t_dir/${nombre_region}_k2t.kt"

            if [[ ! -f "$region_k2t" ]]; then
                echo "⚠️  No existe archivo K2T para región: $region_k2t"
                continue
            fi

            for comuna_file in "${comunas_txt[@]}"; do
                nombre_comuna=$(basename "$comuna_file" .txt)
                comuna_k2t="$comuna_k2t_dir/${nombre_comuna}_k2t.kt"

                if [[ ! -f "$comuna_k2t" ]]; then
                    echo "⚠️  No existe archivo K2T para comuna: $comuna_k2t"
                    continue
                fi

                for relacion in 2 5; do  # contains
                   # echo "🔍 [$matrix_size] $nombre_region vs $nombre_comuna (relación $relacion)"
                    ./exam "$region_file" "$comuna_file" "$relacion" "$matrix_size" >> "$resultados_file"
                    ./relTop "$region_k2t" "$comuna_k2t" "$relacion" "$matrix_size" 1 >> "$resultados_file"
                    ./relTop2 "$region_k2t" "$comuna_k2t" "$relacion" "$matrix_size" 1 >> "$resultados_file"
                done
            done
        done
    done
done

echo "✅  FIN REGIONES-COMUNAS CONTAINS Y COVERS"
