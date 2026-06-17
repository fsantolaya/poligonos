//
// Created by fernando on 23-11-22.
//
#ifndef UTIL_H
#define UTIL_H

#include <string>
#include <cstring>
#include <sys/stat.h>
#include <dirent.h>
#include <stdlib.h>
#include <iostream>
#include <random>
#include <regex>
#include <type_traits>
#include <filesystem>


struct Stats {
    std::string dataset1;       // Primer conjunto de datos
    std::string dataset2;       // Segundo conjunto de datos
    std::string algoritmo;      // Nombre del algoritmo utilizado
    std::string typeBuild;      // Tipo de construcción: prepared o not!
    double queryTime;           // Tiempo de consulta
    int cantPuntos;             // Cantidad de puntos
    int cantPuntos2;
    unsigned long peakRealMem;  // Pico de memoria real utilizada
    unsigned long peakVirtMem;  // Pico de memoria virtual utilizada
    unsigned long deltaPeakRealMem;  // delta Pico de memoria real utilizada
    unsigned long deltaPeakVirtMem;  // delta Pico de memoria virtual utilizada
    unsigned long deltaCurrRealMem;  // DELTA de VmRSS
    unsigned long deltaCurrVirtMem;  // DELTA de VmSize
    bool resultado; 
    int matrixSize;  // Tamaño de la matriz            

  // Constructor por defecto
    Stats()
    : dataset1(""), dataset2(""), algoritmo(""), typeBuild(""),
      queryTime(0.0), cantPuntos(0), cantPuntos2(0),
      peakRealMem(0), peakVirtMem(0),
      deltaPeakRealMem(0), deltaPeakVirtMem(0),
      deltaCurrRealMem(0), deltaCurrVirtMem(0),
      resultado(false), matrixSize(0) {}

    // Método para reiniciar los valores de la estructura
    void reset() {
        dataset1.clear();
        dataset2.clear();
        algoritmo.clear();
        typeBuild.clear();
        queryTime = 0.0;
        cantPuntos = 0;
        cantPuntos2 = 0;
        peakRealMem = 0;
        peakVirtMem = 0;
        deltaPeakRealMem = 0;
        deltaPeakVirtMem = 0;
        deltaCurrRealMem = 0;
        deltaCurrVirtMem = 0;
        resultado = false;
        matrixSize = 0;
    }
};
void imprimeResultadosConsola(const Stats& res) {
    std::cout << "========== RESULTADOS ==========\n";
    std::cout << "Dataset 1         : " << res.dataset1 << '\n';
    std::cout << "Dataset 2         : " << res.dataset2 << '\n';
    std::cout << "Algoritmo         : " << res.algoritmo << '\n';
    std::cout << "Tipo de Build     : " << res.typeBuild << '\n';
    std::cout << "Tiempo Consulta   : " << res.queryTime << " microsegundos (μs)\n";
    std::cout << "Puntos Dataset 1  : " << res.cantPuntos << '\n';
    std::cout << "Puntos Dataset 2  : " << res.cantPuntos2 << '\n';
    std::cout << "Peak RAM          : " << res.peakRealMem << " KB\n";
    std::cout << "Peak Virtual      : " << res.peakVirtMem << " KB\n";
    std::cout << "DELTA Peak RAM        : " << res.deltaPeakRealMem << " KB\n";
    std::cout << "DELTA Peak Virtual    : " << res.deltaPeakVirtMem << " KB\n";
    std::cout << "DELTA Curr RAM        : " << res.deltaCurrRealMem << " KB\n";
    std::cout << "DELTA Curr Virtual    : " << res.deltaCurrVirtMem << " KB\n";
    std::cout << "Resultado         : " << (res.resultado ? "true" : "false") << '\n';
    std::cout << "Tamaño de Matriz  : " << res.matrixSize << '\n';
    std::cout << "================================\n";
}
// Función para imprimir el encabezado de las estadísticas
void printHeader() {
    printf("%-20s|%-20s|%-12s|%-16s|"
           "%15s|%15s|%15s|%15s|%15s|"
           "%15s|%15s|%15s|%15s|%15s|%12s|\n",
           "DATASET 1", "DATASET 2", "ALGORITHM", "TYPE BUILD",
           "QUERY TIME", "PEAK RAM", "PEAK VIRT",
           "DELTA PEAK RAM", "DELTA PEAK VIRT",
           "DELTA CURR RAM", "DELTA CURR VIRT",
           "RESULT", "PUNTOS POLY 1", "PUNTOS POLY 2", "MATRIX SIZE");
}

void printStats(const Stats &s) {
    printf("%-20s|%-20s|%-12s|%-16s|"
           "%15.2f|%15lu|%15lu|%15lu|%15lu|"
           "%15lu|%15lu|%15s|%15d|%15d|%12d|\n",
           s.dataset1.c_str(),
           s.dataset2.c_str(),
           s.algoritmo.c_str(),
           s.typeBuild.c_str(),
           s.queryTime,
           s.peakRealMem,
           s.peakVirtMem,
           s.deltaPeakRealMem,
           s.deltaPeakVirtMem,
           s.deltaCurrRealMem,
           s.deltaCurrVirtMem,
           s.resultado ? "TRUE" : "FALSE",
           s.cantPuntos,
           s.cantPuntos2,
           s.matrixSize);
}

int checkFileExist(char file[]);
int fileIsEmpty(char file[]);
void printHeader();
void printStats(const Stats& stats);

void imprimeResultados(Stats & resultados){
    char *homedir = getenv("HOME");
    strcat(homedir, "/RESULTADOS/resultPoligonos.txt");
    if (checkFileExist(homedir) == 1 && fileIsEmpty(homedir) == 1) {
        printHeader();
        fflush(stdout);
    }
    printStats(resultados);
    fflush(stdout);
}

int extraerCantidadPuntos(const std::string& filename) {
    std::regex pattern(R"(poligono_(\d+)_)");
    std::smatch match;
    if (std::regex_search(filename,match,pattern)) {
        return std::stoi(match[1].str());
    }
    return -1;
}

std::string getBaseName(const std::string &path) {
    size_t lastSlash = path.find_last_of("/\\");
    std::string filename = (lastSlash == std::string::npos) ? path : path.substr(lastSlash + 1);
    size_t lastDot = filename.find_last_of(".");
    return (lastDot == std::string::npos) ? filename : filename.substr(0, lastDot);
}
char* getFullBaseName(const char* inputPath) {
    std::filesystem::path inputFilePath(inputPath);
    std::filesystem::path parentDir = inputFilePath.parent_path();           // directorio del archivo
    std::string stem = inputFilePath.stem().string();                        // nombre sin extensión

    std::string outputBase = (parentDir / stem).string();                    // path completo sin extensión

    // Convertimos a char* para usar con loadRepresentation/saveRepresentation
    char *basename = new char[outputBase.size() + 1];
    std::strcpy(basename, outputBase.c_str());

    return basename;
}


const int CONVERSION_VALUE = 1024;

int checkFileExist(char file[]){
    struct stat st;
    return !stat(file, &st);
}

int fileIsEmpty(char file[]){
    FILE *fp = fopen( file,"r" );
    int c = getc(fp);
    if (c == EOF)
        return 1;
    ungetc(c, fp);
    fclose(fp);
    return 0;

}

#endif // UTIL_H
