#include <iostream>
#include "libs/kTree.h"
#include <ctime> 
#include <fstream>
#include <dirent.h>
#include <sys/types.h>
#include <cmath>
#include <filesystem>
using namespace std;

MREP * createCompactPolygon(char*);


int main(int argc, char **argv) {

   if (argc < 2) {
        std::cout << argv[0] << " <poligono1.txt>" << std::endl;
        return -1;
    }


    const char* inputPath = argv[1];
    //construimos
    MREP *rep1 = createCompactPolygon(argv[1]);
    
    // Obtener el path base sin la extensión .txt
    std::filesystem::path inputFilePath(inputPath);
    std::filesystem::path parentDir = inputFilePath.parent_path();   // directorio del archivo
    std::string stem = inputFilePath.stem().string();                // nombre sin extensión

    std::string outputBase = (parentDir / stem).string();            // path completo sin extensión

    // Convertimos a char* para la función
    char *basename = new char[outputBase.size() + 1];
    strcpy(basename, outputBase.c_str());

    // Guardamos
    saveRepresentation(rep1, basename);

    delete[] basename;    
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

