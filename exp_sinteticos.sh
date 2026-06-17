#!/bin/bash
resultados_file="$HOME/RESULTADOS/resultPoligonos.txt"
# Directorio donde se encuentran los datasets
dataset_dir="../SINTETICOS/262144"
export LD_LIBRARY_PATH=$HOME/geos-local/lib:$LD_LIBRARY_PATH

# Lista de números de vértices
vertices_list=(50 100 500 1000)
# Rango de índices
num_indices=50
matrix_size=262144
# Rango de relaciones topológicas
for vertices in "${vertices_list[@]}"; do
    for i in $(seq 1 $num_indices); do
        for j in $(seq 1 $num_indices); do
            for relacion in $(seq 0 5); do
                #if [[ $i -eq $j ]]; then
                 #   continue
                #fi
                # Construir los nombres de los archivos
                poligono1="${dataset_dir}/poligono_${vertices}_${i}.txt"
                poligono2="${dataset_dir}/poligono_${vertices}_${j}.txt"
                archivo1_k2t="${dataset_dir}/K2T/poligono_${vertices}_${i}_k2t.kt"
                archivo2_k2t="${dataset_dir}/K2T/poligono_${vertices}_${j}_k2t.kt"

                # Verificar si los archivos existen antes de ejecutar
                if [[ -f "$poligono1" && -f "$poligono2" ]]; then
                    ./exam "$poligono1" "$poligono2" "$relacion" "$matrix_size" >> "$resultados_file"
                    ./relTop "$archivo1_k2t" "$archivo2_k2t" "$relacion" "$matrix_size" >> "$resultados_file"
                else
                    echo "Archivo no encontrado: $poligono1 o $poligono2" >&2
                fi
            done
        done    
    done
done

echo "FIN K2-GEOS"
