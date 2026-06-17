#include <iostream>
#include "utils/utils.h"
#include "libs/kTree.h"
#include <ctime> 
#include <fstream>
#include <dirent.h>
#include <sys/types.h>
#include <cmath>
#include <filesystem>


using namespace std;

MREP * createCompactPolygon(char*);
#include <stdio.h>

int compareMREPsDebug(MREP *a, MREP *b) {
    if (a->numberOfNodes != b->numberOfNodes) {
        printf("Falla numberOfNodes: a=%u, b=%u\n", a->numberOfNodes, b->numberOfNodes);
        return 0;
    }

    if (a->numberOfEdges != b->numberOfEdges) {
        printf("Falla numberOfEdges: a=%u, b=%u\n", a->numberOfEdges, b->numberOfEdges);
        return 0;
    }

    if (a->maxLevel != b->maxLevel) {
        printf("Falla maxLevel: a=%u, b=%u\n", a->maxLevel, b->maxLevel);
        return 0;
    }

    if (a->btl_len != b->btl_len) {
        printf("Falla btl_len: a=%u, b=%u\n", a->btl_len, b->btl_len);
        return 0;
    }

    if (a->bt_len != b->bt_len) {
        printf("Falla bt_len: a=%u, b=%u\n", a->bt_len, b->bt_len);
        return 0;
    }

    if (a->bp_len != b->bp_len) {
        printf("Falla bp_len: a=%u, b=%u\n", a->bp_len, b->bp_len);
        return 0;
    }

    // Comparar bitRankW32Int
    if (a->btl->factor != b->btl->factor) {
        printf("Falla btl->factor: a=%u, b=%u\n", a->btl->factor, b->btl->factor);
        return 0;
    }

    if (a->btl->s != b->btl->s) {
        printf("Falla btl->s: a=%u, b=%u\n", a->btl->s, b->btl->s);
        return 0;
    }

    if (a->btl->n != b->btl->n) {
        printf("Falla btl->n: a=%u, b=%u\n", a->btl->n, b->btl->n);
        return 0;
    }

    if (a->btl->b != b->btl->b) {
        printf("Falla btl->b: a=%u, b=%u\n", a->btl->b, b->btl->b);
        return 0;
    }

    uint n2 = a->btl_len;
    for (uint i = 0; i < n2 / W + 1; i++) {
        if (a->btl->data[i] != b->btl->data[i]) {
            printf("Falla btl->data[%u]: a=%u, b=%u\n", i, a->btl->data[i], b->btl->data[i]);
            return 0;
        }
    }

    uint s = a->btl->s;
    uint n = a->btl->n;
    for (uint i = 0; i < n / s + 1; i++) {
        if (a->btl->Rs[i] != b->btl->Rs[i]) {
            printf("Falla btl->Rs[%u]: a=%u, b=%u\n", i, a->btl->Rs[i], b->btl->Rs[i]);
            return 0;
        }
    }

    // Comparar tp
    for (uint i = 0; i < a->bp_len / W + 1; i++) {
        if (a->tp[i] != b->tp[i]) {
            printf("Falla tp[%u]: a=%u, b=%u\n", i, a->tp[i], b->tp[i]);
            return 0;
        }
    }

    printf("Los MREP son iguales.\n");
    return 1;
}
int compareMREPs(MREP *a, MREP *b) {
    if (a->numberOfNodes != b->numberOfNodes) return 0;
    if (a->numberOfEdges != b->numberOfEdges) return 0;
    if (a->maxLevel != b->maxLevel) return 0;
    if (a->btl_len != b->btl_len) return 0;
    if (a->bt_len != b->bt_len) return 0;
    if (a->bp_len != b->bp_len) return 0;

    // Comparar bitRankW32Int
    if (a->btl->factor != b->btl->factor) return 0;
    if (a->btl->s != b->btl->s) return 0;
    if (a->btl->n != b->btl->n) return 0;
    if (a->btl->b != b->btl->b) return 0;

    uint n2 = a->btl_len;
    for (uint i = 0; i < n2 / W + 1; i++) {
        if (a->btl->data[i] != b->btl->data[i]) return 0;
    }

    uint s = a->btl->s;
    uint n = a->btl->n;
    for (uint i = 0; i < n / s + 1; i++) {
        if (a->btl->Rs[i] != b->btl->Rs[i]) return 0;
    }

    // Comparar tp
    for (uint i = 0; i < a->bp_len / W + 1; i++) {
        if (a->tp[i] != b->tp[i]) return 0;
    }

    // Todo coincide
    return 1;
}


int main(int argc, char **argv) {

   if (argc < 2) {
        std::cout << argv[0] << " <poligono1.txt>" << std::endl;
        return -1;
    }

   const char* inputPath = argv[1];
 // Obtener el path base sin la extensión .txt
    std::filesystem::path inputFilePath(inputPath);
    std::filesystem::path parentDir = inputFilePath.parent_path();   // directorio del archivo
    std::string stem = inputFilePath.stem().string();                // nombre sin extensión
    std::string outputBase = (parentDir / stem).string();            // path completo sin extensión

    // Convertimos a char* para la función
    char *basename = new char[outputBase.size() + 1];
    strcpy(basename, outputBase.c_str());
   
   MREP *rep11 = createCompactPolygon(argv[1]); //lo creo
   
   saveRepresentation(rep11,basename); //lo guardo
   cout <<"base name is: "<< basename<<endl;
   MREP *rep1 = loadRepresentation(basename); //levanto desde el archivo guardado..
   cout<< "Numero de puntos del k2tree creado: "<< rep11->numberOfEdges<<endl;
   cout<< "Numero de puntos del k2tree levantado: "<< rep1->numberOfEdges<<endl;

    compareMREPsDebug(rep11,rep1);

    if (compareMREPs(rep11, rep1)) { //quedo bien guardado??
        printf("✅ Las representaciones son iguales.\n");
    } else {
        printf("❌ Las representaciones NO son iguales.\n");
    }

    cout <<"MAX LEVEL IS: "<< rep1->maxLevel<<endl;
    cout <<"Number of edges is: "<< rep1->numberOfEdges<<endl;   
    cout <<"Number of nodes is: "<< rep1->numberOfNodes<<endl;
       
    cout<<"Disjoint: debiera ser false:  " << (callerPolyDisjoint(rep1,rep11)? "TRUE":"FALSE") << endl;//lo creo
    cout<<"Overlap: debiera ser false: " << (callerPolyOverlap(rep1,rep11)? "TRUE":"FALSE") << endl;//lo creo
    cout<<"Contains: debiera ser false: " << (callerPolyContains(rep1,rep11)? "TRUE":"FALSE") << endl;//lo creo
    cout<<"Touches: debiera ser false: " << (callerPolyMeet(rep1,rep11)? "TRUE":"FALSE") << endl;//lo creo
    cout<<"Equals: debiera ser true: " << (polyEquals(rep1,rep11)? "TRUE":"FALSE") << endl;//lo creo
    cout<<"Covers: debiera ser true: " << (callerPolyCovers(rep1,rep11)? "TRUE":"FALSE") << endl;//lo creo

    cout<<"Haciendo checkLink por cada punto del poligono"<<endl;  
    std::ifstream inputPolygon(argv[1]);
     if (!inputPolygon.is_open()) {
        std::cerr << "Error: no se puede abrir el archivo "  <<  argv[1]  << std::endl;
        exit(-1);
     }
    uint sizeMatrix, ones;
    uint x,y;
    inputPolygon >> sizeMatrix >> ones;
    uint index = 0;
    uint conta = 0;
    cout<< "size of matrix from file is: "<< sizeMatrix <<endl;
    cout<< "ones from file is: "<< ones <<endl;

    while (index < ones ){
        inputPolygon >> x >> y;
        uint result = checkLink(rep1,x,y);
        if(result==1){
            conta++;
        }else{
         cout << "x: "<<x<<" y: "<<y<<endl;
        }
        index++;
     }
     if(conta == index){
        cout << "✅ test paso!"<<endl;
     }else{

         cout << "❌ no  paso!, contador es: " << conta << " diferencia de : "<< (index - conta)<<" Puntos"<<endl;
     }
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