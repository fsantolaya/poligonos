#!/bin/bash

resultados_file="$HOME/RESULTADOS/resultPoligonos.txt"
errores_file="$HOME/RESULTADOS/erroresPoligonos.txt"

export LD_LIBRARY_PATH=$HOME/geos-local/lib:$LD_LIBRARY_PATH

matrix_sizes=(131072)

for matrix_size in "${matrix_sizes[@]}"; do
    dataset_dir="../REAL/regiones/$matrix_size"
    k2t_dir="$dataset_dir/K2T"

    archivos=("$dataset_dir"/*.txt)
    num_archivos=${#archivos[@]}

    for ((i = 0; i < num_archivos; i++)); do
        for ((j = 0; j < num_archivos; j++)); do

            archivo1="${archivos[$i]}"
            archivo2="${archivos[$j]}"

            nombre1=$(basename "$archivo1" .txt)
            nombre2=$(basename "$archivo2" .txt)

            archivo1_k2t="$k2t_dir/${nombre1}_k2t.txt"
            archivo2_k2t="$k2t_dir/${nombre2}_k2t.txt"

            for relacion in {0..5}; do
                #echo "REL=$relacion"

               # echo "RUN exam: $archivo1 | $archivo2 | $relacion | $matrix_size"
                ./exam "$archivo1" "$archivo2" "$relacion" "$matrix_size" >> "$resultados_file"
                rc=$?
                if [[ $rc -ne 0 ]]; then
                    echo "ERROR exam (rc=$rc): $archivo1 | $archivo2 | rel=$relacion | size=$matrix_size" | tee -a "$errores_file"
                    continue
                fi

                #echo "RUN relTop: $archivo1_k2t | $archivo2_k2t | $relacion | $matrix_size"
                ./relTop "$archivo1_k2t" "$archivo2_k2t" "$relacion" "$matrix_size" 1 >> "$resultados_file"
                rc=$?
                if [[ $rc -ne 0 ]]; then
                    echo "ERROR relTop (rc=$rc): $archivo1_k2t | $archivo2_k2t | rel=$relacion | size=$matrix_size" | tee -a "$errores_file"
                    continue
                fi

              #  echo "RUN relTop2: $archivo1_k2t | $archivo2_k2t | $relacion | $matrix_size"
                ./relTop2 "$archivo1_k2t" "$archivo2_k2t" "$relacion" "$matrix_size" 1 >> "$resultados_file"
                rc=$?
                if [[ $rc -ne 0 ]]; then
                    echo "ERROR relTop2 (rc=$rc): $archivo1 | $archivo2 | rel=$relacion | size=$matrix_size" | tee -a "$errores_file"
                    continue
                fi

            done
        done
    done
done

echo "FIN"