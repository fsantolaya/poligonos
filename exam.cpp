#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <geos_c.h>
#include <cmath>
#include <unistd.h>
#include "utils/TimeMesure.h"
#include "utils/MemoryMeasure.h"
#include "utils/utils.h"


void readPolygonFromFile(const std::string& filename, std::string& wkt, int& cantPuntos) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error al abrir el archivo: " << filename << std::endl;
        exit(1);
    }
    int matrizSize;
    file >> matrizSize ;//no usado por este codigo por  el momento.. geos no lo necesita..

    int numVertices;
    file >> numVertices;
	cantPuntos = numVertices;
    if (numVertices <= 0) {
        std::cerr << "El número de vértices debe ser mayor que cero." << std::endl;
        exit(1);
    }

    std::vector<std::pair<double, double> > vertices;
    int x, y;

    for (int i = 0; i < numVertices; ++i) {
        file >> x >> y;
        vertices.emplace_back(x, y);
    }

    // Formatear el WKT
    std::ostringstream wktStream;
    wktStream << "POLYGON((";

    for (size_t i = 0; i < vertices.size(); ++i) {
        wktStream << vertices[i].first << " " << vertices[i].second;
        if (i < vertices.size() - 1) {
            wktStream << ", ";
        }
    }

    // Cerrar el polígono
    wktStream << ", " << vertices[0].first << " " << vertices[0].second << "))"; // Cerrar el polígono
    wkt = wktStream.str();

    file.close();
}

GEOSGeometry* createPolygon(const std::string& wkt) {
    GEOSWKTReader* reader = GEOSWKTReader_create();
    GEOSGeometry* geom = GEOSWKTReader_read(reader, wkt.c_str());
    GEOSWKTReader_destroy(reader);
    
    if (geom == nullptr) {
        std::cerr << "Error al crear la geometría a partir del WKT." << std::endl;
    }
    return geom;
}

int ejecutaRelacion(int relation, GEOSGeometry* geom1, GEOSGeometry* geom2) {
    
    switch (relation) {
        case 0: return GEOSOverlaps(geom1, geom2);
        case 1: return GEOSDisjoint(geom1, geom2);
        case 2: return GEOSContains(geom1, geom2);
        case 3: return GEOSTouches(geom1, geom2);
        case 4: return GEOSEquals(geom1, geom2);
        case 5: return GEOSCovers(geom1, geom2);
        default:
            std::cerr << "Relación desconocida: " << relation << std::endl;
            return -1;
    }

}

void createPolygonFromFile(const char* filename, GEOSGeometry*& geom, std::string& dataset,  int& cantPuntos) {
    std::string wkt;
    
    // Leer el polígono desde el archivo
    readPolygonFromFile(filename, wkt, cantPuntos);

    // Crear el polígono
    geom = createPolygon(wkt);

    // Guardar el nombre del dataset
    dataset = getBaseName(filename);
}

void executeExperiment(GEOSGeometry* geom1, GEOSGeometry* geom2, int relation, Stats& resultados) {
    if (geom1 != nullptr && geom2 != nullptr) {
        // Medición antes
        MemorySnapshot before = getMemorySnapshot();

        // Ejecutar la relación topológica y obtener el resultado
        Cronometer *crono = cCronometer();
        double timehdk2 = 0.0;
        start_clock(crono);
        int result = ejecutaRelacion(relation, geom1, geom2);
        timehdk2 = (double)(stop_clock(crono) * 1000000.0);

        // Medición después
        MemorySnapshot after = getMemorySnapshot();
        
        resultados.deltaPeakRealMem = (after.peakRealMem > before.peakRealMem) ? (after.peakRealMem - before.peakRealMem) : 0;
        resultados.deltaPeakVirtMem = (after.peakVirtMem > before.peakVirtMem) ? (after.peakVirtMem - before.peakVirtMem) : 0;

        resultados.deltaCurrRealMem = (after.currRealMem > before.currRealMem) ? (after.currRealMem - before.currRealMem) : 0;
        resultados.deltaCurrVirtMem = (after.currVirtMem > before.currVirtMem) ? (after.currVirtMem - before.currVirtMem) : 0;

        resultados.queryTime = timehdk2;
        resultados.resultado = result;
        resultados.peakRealMem = getResidentMemory();
        resultados.peakVirtMem = getVirtualMemory();
        free(crono);
    }
    imprimeResultados(resultados);
  //  imprimeResultadosConsola(resultados);
    // Liberar recursos
    GEOSGeom_destroy(geom1);
    GEOSGeom_destroy(geom2);
   
}

int main(int argc, char **argv) {
    if (argc < 5) {
        std::cout << argv[0] << " <poligono1.txt> <poligono2.txt> <relacion (0-5)> <matrixSize>" << std::endl;
        std::cout << "Relaciones:" << std::endl;
        std::cout << "0: Overlaps" << std::endl;
        std::cout << "1: Disjoint" << std::endl;
        std::cout << "2: Contains" << std::endl;
        std::cout << "3: Touches" << std::endl;
        std::cout << "4: Equals" << std::endl;
        std::cout << "5: Covers" << std::endl;
        return -1;
    }

    Stats resultados;
    GEOSGeometry* geom1 = nullptr;
    GEOSGeometry* geom2 = nullptr;
    
    // Inicializar GEOS
    initGEOS(nullptr, nullptr);
    int relation = std::stoi(argv[3]);
    int matrixSize = std::stoi(argv[4]);
    resultados.matrixSize = matrixSize;
    switch (relation) {
        case 0:
            resultados.algoritmo = "OVERLAP";
            break;
        case 1:
            resultados.algoritmo = "DISJOINT";
            break;
        case 2:
            resultados.algoritmo = "CONTAINS";
            break;
        case 3:
            resultados.algoritmo = "TOUCHES";
            break;
        case 4:
            resultados.algoritmo = "EQUALS";
            break;
        case 5:
            resultados.algoritmo = "COVER";
            break;
    }

        // Crear los polígonos uno por uno
        createPolygonFromFile(argv[1], geom1, resultados.dataset1, resultados.cantPuntos);
        createPolygonFromFile(argv[2], geom2, resultados.dataset2, resultados.cantPuntos2);
        resultados.typeBuild="GEOS";
        executeExperiment(geom1,geom2,relation,resultados);

    finishGEOS();

    return 0;
}