#include <iostream>
#include <ctime> 
#include <fstream>
#include <dirent.h>
#include <sys/types.h>
#include <cmath>
#include <filesystem>
#include "utils/utils.h"
#include "utils/TimeMesure.h"
#include "utils/MemoryMeasure.h"
#include "libs/kTree.h"

using namespace std;

MREP * createCompactPolygon(char*);


bool ejecutaRelacion(int relation, MREP *rep1, MREP *rep2) {
    
    switch (relation) {
        case 0: return superPolyOverlap(rep1,rep2);
        case 1: return superPolyDisjoint(rep1, rep2);
        case 2: return superPolyContains(rep1,rep2);
        case 3: return superPolyMeet(rep1,rep2);
        case 4: return polyEquals(rep1,rep2);
        case 5: return superPolyCovers(rep1,rep2);
        default:
            std::cerr << "Relación desconocida: " << relation << std::endl;
            return -1;
    }
}
void executeExperiment(int relation, MREP *rep1, MREP *rep2, Stats &resultados){
    Cronometer *crono = cCronometer();
    double timehdk2 = 0.0;
    bool result;
   
    switch (relation) {
        case 0: // Overlaps
            resultados.algoritmo = "SUP.OVERLAP";
          // result = callerPolyOverlap(rep1,rep2);
            break;
        case 1: // Disjoint
            resultados.algoritmo = "SUP.DISJOINT";
          //  result = callerPolyDisjoint(rep1, rep2);
            break;
        case 2: // Within
            resultados.algoritmo = "SUP.CONTAINS";
           // result = callerPolyContains(rep1,rep2);
            break;
        case 3: // Touches
            resultados.algoritmo = "SUP.TOUCHES";
            //result = callerPolyMeet(rep1,rep2);
            // Lógica para verificar si los polígonos se tocan
            break;
        case 4: // Equals
            resultados.algoritmo = "SUP.EQUALS";
          //  cout << "ejecutando... "<< resultados.algoritmo << endl;
           // result = polyEquals(rep1,rep2);
            break;
        case 5: // Covers
            resultados.algoritmo = "SUP.COVER";
           // result = callerPolyCovers(rep1,rep2);
            // Lógica para verificar si un polígono cubre al otro
            break;
        default:
            std::cerr << "Relación no válida." << std::endl;
            return;
    }
    // Medición de memoria antes
    MemorySnapshot before = getMemorySnapshot();

    start_clock(crono);
    resultados.resultado =  ejecutaRelacion(relation,rep1,rep2);
    timehdk2 = (double)(stop_clock(crono) * 1000000.0);
    // Medición de memoria después
    MemorySnapshot after = getMemorySnapshot();

    resultados.queryTime = timehdk2;
     // Guardar DELTAS de picos (ya existentes en tu struct)
    resultados.deltaPeakRealMem = (after.peakRealMem > before.peakRealMem) ? (after.peakRealMem - before.peakRealMem) : 0;
    resultados.deltaPeakVirtMem = (after.peakVirtMem > before.peakVirtMem) ? (after.peakVirtMem - before.peakVirtMem) : 0;

    // Guardar nuevos DELTAS de memoria actual
    resultados.deltaCurrRealMem = (after.currRealMem > before.currRealMem)? (after.currRealMem - before.currRealMem) : 0;
    resultados.deltaCurrVirtMem = (after.currVirtMem > before.currVirtMem) ? (after.currVirtMem - before.currVirtMem) : 0;

    resultados.peakRealMem = getResidentMemory();
    resultados.peakVirtMem = getVirtualMemory();
    free(crono);
}


int main(int argc, char **argv) {

   
    if (argc < 6) {
        std::cout << argv[0]
                  << " <poligono1.txt> <poligono2.txt> <relacion (0-5)> <matrixSize> <modo>" 
                  << std::endl;

        std::cout << "Relaciones:" << std::endl;
        std::cout << "0: Super Overlaps" << std::endl;
        std::cout << "1: Super Disjoint" << std::endl;
        std::cout << "2: Super Contains" << std::endl;
        std::cout << "3: Super Touches" << std::endl;
        std::cout << "4: Equals" << std::endl;
        std::cout << "5: Super Covers" << std::endl;

        std::cout << "Modo:" << std::endl;
        std::cout << "0: Construir K2Tree desde los polígonos" << std::endl;
        std::cout << "1: Cargar K2Tree desde archivo .kt" << std::endl;

        return -1;
    }

    Stats resultados;

    int relation = std::stoi(argv[3]);
    int matrixSize = std::stoi(argv[4]);
    int modo = std::stoi(argv[5]);

    resultados.matrixSize = matrixSize;
    resultados.dataset1 = getBaseName(argv[1]);
    resultados.dataset2 = getBaseName(argv[2]);

    MREP *rep1 = NULL;
    MREP *rep2 = NULL;

    if (modo == 0) {
        rep1 = createCompactPolygon(argv[1]);
        rep2 = createCompactPolygon(argv[2]);
    }
    else if (modo == 1) {
        char* base1 = getFullBaseName(argv[1]);
        char* base2 = getFullBaseName(argv[2]);

        rep1 = loadRepresentation(base1);
        rep2 = loadRepresentation(base2);
        delete[] base1;
        delete[] base2;
    }
    else {
        std::cout << "Error: modo inválido. Use 0 para construir o 1 para cargar." << std::endl;
        return -1;
    }
    
    if (rep1 == NULL || rep2 == NULL) {
        std::cout << "Error: no se pudo obtener una de las representaciones." << std::endl;

        if (rep1 != NULL)
            destroyRepresentation(rep1);

        if (rep2 != NULL)
            destroyRepresentation(rep2);

        return -1;
    }
    resultados.typeBuild = "K2TREE";
    resultados.cantPuntos = rep1->numberOfEdges;
    resultados.cantPuntos2 = rep2->numberOfEdges;

    executeExperiment(relation, rep1, rep2, resultados);

    imprimeResultados(resultados);
    //imprimeResultadosConsola(resultados);
    destroyRepresentation(rep1);
    destroyRepresentation(rep2);

    return 0;
}



//----------------------GG----------------------------------
// Crea un poligono con la estructura compacta propuesta 
// Los bordes se indican con 1 y en tp  se indica si un 0 es 
// interior o exterior
//----------------------------------------------------------
 MREP * createCompactPolygon(char *file){
     std::ifstream inputPolygon(file);
     if (!inputPolygon.is_open()) {
        std::cerr << "Error: no se puede abrir el archivo "  <<  file  << std::endl;
        exit(-1);
     }
     uint sizeMatrix, ones;
     uint x,y;
     inputPolygon >> sizeMatrix >> ones;
   
     unsigned int* Y = new unsigned int[ones];
     unsigned int* X = new unsigned int[ones];
      uint index = 0;
      while (index < ones ){
        inputPolygon >> x >> y;
        Y[index] = y;
        X[index] = x;
        index++;
     }

     // Create a vectorial polygon
     int sizePolygon=0;
     inputPolygon >> sizePolygon;
     Point * Polygon = (Point *) malloc(sizeof(Point)*sizePolygon);
     for (int i=0; i < sizePolygon; i++){
       inputPolygon >> Polygon[i].x >> Polygon[i].y ;
     }

    inputPolygon.close(); 

    uint lineCount =  ones;
    uint max_level = ceil(log(sizeMatrix) / log(K))-1;
 
    MREP * rep = compactCreateKTree(Y, X, sizeMatrix, lineCount, max_level);
    uint zeros = countZeros(rep,0,0);
    rep->tp = (uint *) malloc(sizeof(uint)*zeros);
    for(int i=0;i<zeros/W+1;i++) rep->tp[i]=0;
    rep->bp_len = zeros;
    assignZeros(rep,0,0,0,rep->numberOfNodes,0,rep->numberOfNodes, Polygon, sizePolygon);
    
    return rep;
 }



/*
//----------------------GG----------------------------------
// Crea un poligono con la estructura compacta propuesta 
// Los bordes se indican con 1 y en tp  se indica si un 0 es 
// interior o exterior
//----------------------------------------------------------
 MREP * createCompactPolygon(char *file,  int* cantidadPuntos){
     std::ifstream inputPolygon(file);
     if (!inputPolygon.is_open()) {
        std::cerr << "Error: no se puede abrir el archivo "  <<  file  << std::endl;
        exit(-1);
     }
     uint sizeMatrix, ones;
     uint x,y;
     inputPolygon >> sizeMatrix >> ones;
   
     unsigned int* Y = new unsigned int[ones];
     unsigned int* X = new unsigned int[ones];
      uint index = 0;
      while (index < ones ){
        inputPolygon >> x >> y;
        Y[index] = y;
        X[index] = x;
        index++;
     }

     // Create a vectorial polygon
    *cantidadPuntos = ones;
     int sizePolygon=0;
     inputPolygon >> sizePolygon;
     Point * Polygon = (Point *) malloc(sizeof(Point)*sizePolygon);
     for (int i=0; i < sizePolygon; i++){
       inputPolygon >> Polygon[i].x >> Polygon[i].y ;
     }

    inputPolygon.close(); 

    uint lineCount =  ones;
    //uint max_level = floor(log(sizeMatrix) / log(K));
    uint max_level = ceil(log(sizeMatrix) / log(K))-1;
  //  std::cerr << "SIZE OF MATRIX: "<< sizeMatrix<< std::endl;
  //  std::cerr << "MAX LEVEL IS: "<< max_level<< std::endl;
  //  std::cerr << "FILE:" << file << std::endl;
  //  std::cerr << "ONES:" << lineCount << std::endl;
    
    MREP * rep = compactCreateKTree(Y, X, sizeMatrix, lineCount, max_level);
    uint zeros = countZeros(rep,0,0);
    rep->tp = (uint *) malloc(sizeof(uint)*zeros);
    for(int i=0;i<zeros/W+1;i++) rep->tp[i]=0;
    rep->bp_len = zeros;
    assignZeros(rep,0,0,0,rep->numberOfNodes,0,rep->numberOfNodes, Polygon, sizePolygon);
    delete[] Y;
    delete[] X;
    free(Polygon);
    return rep;
 }

*/