#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <geos_c.h>
#include "utils/utils.h"
#include <unistd.h>

void readPolygonFromFile(const std::string &filename, std::string &wkt)
{
    std::ifstream file(filename);
    if (!file.is_open())
    {
        std::cerr << "Error al abrir el archivo: " << filename << std::endl;
        exit(1);
    }
    int matrizSize;
    file >> matrizSize; // no usado por este codigo por  el momento.. geos no lo necesita..

    int numVertices;
    file >> numVertices;
    if (numVertices <= 0)
    {
        std::cerr << "El número de vértices debe ser mayor que cero." << std::endl;
        exit(1);
    }

    std::vector<std::pair<double, double>> vertices;
    int x, y;

    for (int i = 0; i < numVertices; ++i)
    {
        file >> x >> y;
        vertices.emplace_back(x, y);
    }

    // Formatear el WKT
    std::ostringstream wktStream;
    wktStream << "POLYGON((";

    for (size_t i = 0; i < vertices.size(); ++i)
    {
        wktStream << vertices[i].first << " " << vertices[i].second;
        if (i < vertices.size() - 1)
        {
            wktStream << ", ";
        }
    }

    // Cerrar el polígono
    wktStream << ", " << vertices[0].first << " " << vertices[0].second << "))"; // Cerrar el polígono
    wkt = wktStream.str();

    file.close();
}

GEOSGeometry *createPolygon(const std::string &wkt)
{
    GEOSWKTReader *reader = GEOSWKTReader_create();
    GEOSGeometry *geom = GEOSWKTReader_read(reader, wkt.c_str());
    GEOSWKTReader_destroy(reader);

    if (geom == nullptr)
    {
        std::cerr << "Error al crear la geometría a partir del WKT." << std::endl;
    }
    return geom;
}

void createPolygonFromFile(const char *filename, GEOSGeometry *&geom)
{
    std::string wkt;

    // Leer el polígono desde el archivo
    readPolygonFromFile(filename, wkt);

    // Crear el polígono
    geom = createPolygon(wkt);

    // Guardar el nombre del dataset
    //  dataset = extractFilename(filename);
}

int main(int argc, char **argv)
{
    if (argc < 4)
    {
        std::cout << argv[0] << " <poligono1.txt> <poligono2.txt> <relacion (0-5)>" << std::endl;
        std::cout << "Relaciones:" << std::endl;
        std::cout << "0: Overlaps" << std::endl;
        std::cout << "1: Disjoint" << std::endl;
        std::cout << "2: Within" << std::endl;
        std::cout << "3: Touches" << std::endl;
        std::cout << "4: Equals" << std::endl;
        std::cout << "5: Covers" << std::endl;
        return -1;
    }

    GEOSGeometry *geom1 = nullptr;
    GEOSGeometry *geom2 = nullptr;

    // Inicializar GEOS
    initGEOS(nullptr, nullptr);
    int relation = std::stoi(argv[3]);

    // Crear los polígonos uno por uno
    createPolygonFromFile(argv[1], geom1);
    createPolygonFromFile(argv[2], geom2);
    bool rs = 0;
    switch (relation)
    {
    case 0:
        rs = GEOSOverlaps(geom1, geom2);
        std::cout << "OVERLAPS ES: " << std::boolalpha << rs;
        break;
    case 1:
        rs = GEOSDisjoint(geom1, geom2);
        std::cout << "DISJOINT ES: " << std::boolalpha << rs;
        break;
    case 2:
        rs = GEOSWithin(geom1, geom2);
        std::cout << "WHITIN ES: " << std::boolalpha << rs;
        break;
    case 3:
        rs = GEOSTouches(geom1, geom2);
        std::cout << "TOUCHES ES: " << std::boolalpha << rs;
        break;
    case 4:
        rs = GEOSEquals(geom1, geom2);
        std::cout << "EQUALS ES: " << std::boolalpha << rs;
        break;
    case 5:
        rs = GEOSCovers(geom1, geom2);
        std::cout << "COVERS ES: " << std::boolalpha << rs;
        break;
    default:
        std::cerr << "Relación desconocida: " << relation << std::endl;
        return -1;
    }
    std::cout << std::endl;

    finishGEOS();

    return 0;
}