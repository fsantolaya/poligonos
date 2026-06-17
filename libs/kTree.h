#ifndef KTREE_H
#define KTREE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "bitrankw32int.h"
#include "basic.h"
#include <vector>
#include <utility>
#include <iostream>

#define MAX_INFO 1024*1024+10
#define K 2

// GG
typedef struct point {
    int x;
    int y;
} Point;

typedef struct matrixRep
{
    bitRankW32Int * btl;        //Bitmap representando T:L
    uint * tp;                  //Bitmap T'
    uint btl_len;               //Numero de bits de T:L
    uint bt_len;                //Numero de bits de T
    uint bp_len;                //Numero de bits de T'
    int maxLevel;           //Nivel maximo del arbol
    uint numberOfNodes;
    ulong numberOfEdges;
    uint * div_level_table;
    uint * info;
    uint * info2[2];
    uint * element;
    uint * basex;
    uint * basey;
    int iniq;
    int finq;
}MREP;


MREP * compactCreateKTree(uint * xedges, uint *yedges, uint numberOfNodes,ulong numberOfEdges, uint maxl);

bool callerPolyDisjoint(MREP * rep, MREP * rep2);
bool callerPolyMeet(MREP * rep, MREP * rep2);
bool callerPolyContains(MREP * rep, MREP * rep2);
bool callerPolyCovers(MREP * rep, MREP * rep2);
bool callerPolyOverlap(MREP * rep, MREP *rep2);

bool polyDisjoint(MREP * rep, MREP * rep2, uint pos, uint pos2, uint l);
bool polyMeet(MREP * rep, MREP * rep2, uint pos, uint pos2, uint l, bool * II);
bool polyContains(MREP * rep, MREP * rep2, uint pos, uint pos2, uint l);
bool polyCovers(MREP * rep, MREP * rep2, uint pos, uint pos2, uint l);
void polyOverlap(MREP * rep, MREP *rep2, uint pos, uint pos2, uint l, bool * output);
bool polyEquals(MREP * rep, MREP * rep2);
bool * polyInters(MREP * rep, MREP * rep2, uint pos, uint pos2, uint l);

//super
bool superPolyMeet(MREP * rep, MREP *rep2);
bool superPolyContains(MREP * rep, MREP * rep2);
bool superPolyCovers(MREP * rep, MREP * rep2);
bool superPolyDisjoint(MREP * rep, MREP * rep2);
bool superPolyOverlap(MREP * rep, MREP * rep2);

uint countZeros(MREP * rep,uint pos,uint l);
int PointInsidePolygon (Point punto, Point *poligono, int n);
//void assignZeros(MREP * rep,uint pos,uint l,uint x1, uint x2, uint y1, uint y2, uint ** rect, uint r_size);

void assignZeros(MREP * rep,uint pos,uint l,uint x1, uint x2, uint y1, uint y2,  Point * Polygon, int sizePolygon);



uint checkLink(MREP * rep, uint x, uint y);

uint callerCompactCount(MREP * rep, uint xi, uint xf, uint yi, uint yf);

int * compactFullDecompression(MREP * rep);

MREP * loadRepresentation(char * basename);
void saveRepresentation(MREP * rep, char * basename);
void destroyRepresentation(MREP * rep);


#endif
