#!/bin/bash

export LD_LIBRARY_PATH=$HOME/geos-local/lib:$LD_LIBRARY_PATH
./exam ../REAL/regiones/131072/Araucania_transformado.txt ../REAL/regiones/131072/Metropolitana_transformado.txt 0 131072
./relTop ../REAL/regiones/131072/K2T/Araucania_transformado_k2t ../REAL/regiones/131072/K2T/Metropolitana_transformado_k2t 0 131072
#./relTop2 ../REAL/regiones/131072/K2T/Araucania_transformado_k2t ../REAL/regiones/131072/K2T/Metropolitana_transformado_k2t 0 131072

./exam ../REAL/regiones/131072/Araucania_transformado.txt ../REAL/regiones/131072/Metropolitana_transformado.txt 1 131072
./relTop ../REAL/regiones/131072/K2T/Araucania_transformado_k2t ../REAL/regiones/131072/K2T/Metropolitana_transformado_k2t 1 131072
#./relTop2 ../REAL/regiones/131072/K2T/Araucania_transformado_k2t ../REAL/regiones/131072/K2T/Metropolitana_transformado_k2t 1 131072

./exam ../REAL/regiones/131072/Araucania_transformado.txt ../REAL/regiones/131072/Metropolitana_transformado.txt 2 131072
./relTop ../REAL/regiones/131072/K2T/Araucania_transformado_k2t ../REAL/regiones/131072/K2T/Metropolitana_transformado_k2t 2 131072
#./relTop2 ../REAL/regiones/131072/K2T/Araucania_transformado_k2t ../REAL/regiones/131072/K2T/Metropolitana_transformado_k2t 2 131072

./exam ../REAL/regiones/131072/Araucania_transformado.txt ../REAL/regiones/131072/Metropolitana_transformado.txt 3 131072
./relTop ../REAL/regiones/131072/K2T/Araucania_transformado_k2t ../REAL/regiones/131072/K2T/Metropolitana_transformado_k2t 3 131072
#./relTop2 ../REAL/regiones/131072/K2T/Araucania_transformado_k2t ../REAL/regiones/131072/K2T/Metropolitana_transformado_k2t 3 131072


./exam ../REAL/regiones/131072/Araucania_transformado.txt ../REAL/regiones/131072/Metropolitana_transformado.txt 4 131072
./relTop ../REAL/regiones/131072/K2T/Araucania_transformado_k2t ../REAL/regiones/131072/K2T/Metropolitana_transformado_k2t 4 131072
#./relTop2 ../REAL/regiones/131072/K2T/Araucania_transformado_k2t ../REAL/regiones/131072/K2T/Metropolitana_transformado_k2t 4 131072

./exam ../REAL/regiones/131072/Araucania_transformado.txt ../REAL/regiones/131072/Metropolitana_transformado.txt 5 131072
./relTop ../REAL/regiones/131072/K2T/Araucania_transformado_k2t ../REAL/regiones/131072/K2T/Metropolitana_transformado_k2t 5 131072
#./relTop2 ../REAL/regiones/131072/K2T/Araucania_transformado_k2t ../REAL/regiones/131072/K2T/Metropolitana_transformado_k2t 5 131072

