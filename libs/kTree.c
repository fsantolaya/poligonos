#include "kTree.h"
#include "touchtable.h"
#include <queue>
#include <iostream>
#include <algorithm>
#include <cmath>
#include <stack>
#include <tuple>
#include <cassert>
using namespace std;

// Estructura para representar un punto con coordenadas (x, y) y una distancia asociada
struct Punto
{
    int x, y;
    double distancia;

    Punto(int _x, int _y, double _distancia) : x(_x), y(_y), distancia(_distancia) {}
};

// Clase para comparar puntos en base a su distancia
class ComparePoint{
    public :
        bool operator()(const Punto &p1, const Punto &p2){
            return p1.distancia < p2.distancia; // Max heap, mayor distancia primero
}
}
;
// Función para verificar si el punto q está sobre el segmento pr
bool onSegment(Point p, Point q, Point r)
{
    return q.x <= std::max(p.x, r.x) && q.x >= std::min(p.x, r.x) &&
           q.y <= std::max(p.y, r.y) && q.y >= std::min(p.y, r.y);
}

// Devuelve:
// 0 -> colineales
// 1 -> sentido horario
// 2 -> sentido antihorario
int orientation(Point p, Point q, Point r)
{
    int val = (q.y - p.y) * (r.x - q.x) -
              (q.x - p.x) * (r.y - q.y);
    if (val == 0)
        return 0;
    return (val > 0) ? 1 : 2;
}

// Verifica si los segmentos p1q1 y p2q2 se intersectan
bool doIntersect(Point p1, Point q1, Point p2, Point q2)
{
    int o1 = orientation(p1, q1, p2);
    int o2 = orientation(p1, q1, q2);
    int o3 = orientation(p2, q2, p1);
    int o4 = orientation(p2, q2, q1);

    // Caso general
    if (o1 != o2 && o3 != o4)
        return true;

    // Casos especiales (colineales)
    if (o1 == 0 && onSegment(p1, p2, q1))
        return true;
    if (o2 == 0 && onSegment(p1, q2, q1))
        return true;
    if (o3 == 0 && onSegment(p2, p1, q2))
        return true;
    if (o4 == 0 && onSegment(p2, q1, q2))
        return true;

    return false;
}

typedef struct edgeinfo
{
    uint xval;
    uint yval;
    uint kval;
} tedge;
typedef struct QUEUEOFFCONS
{
    uint offsetL;
    uint offsetR;
    struct QUEUEOFFCONS *link;

} QUEUEOFFCONS;

typedef struct dq dq;
QUEUEOFFCONS *finalQUEUEOFFCONS;
//------------SUPER

bool superPolyDisjoint(MREP * rep, MREP *rep2){
    uint pos, pos2, l;
    unsigned char l1,l2,i1,i2;//,lol,count,child, child2;
    tuple<uint,uint,uint> nodes;
    stack<tuple<uint,uint,uint>> pila;
    nodes = make_tuple(0,0,0);
    pila.push(nodes);
    while(pila.empty() != 1){
        nodes = pila.top();
        pila.pop();
        pos = get<0>(nodes);
        pos2 = get<1>(nodes);
        l = get<2>(nodes);
        l1 = bitread(rep->btl->data,pos,4);//l1=10=0101
        l2 = bitread(rep2->btl->data,pos2,4);
        unsigned char lyl = l1 & l2;
        if(lyl>0){
            if(l==rep->maxLevel) return false;
            else {
                for(int hijo=0;hijo<4;hijo++)
                    if((lyl>>hijo)%2==1){
                        uint posR = rank1(rep->btl,pos+hijo)*K*K;
                        uint posR2 = rank1(rep2->btl,pos2+hijo)*K*K;
                        nodes = make_tuple(posR,posR2,l+1);
                        pila.push(nodes);
                    }
            }
        }
        unsigned char offset,offset2;
        l1==15?offset=0: offset=__builtin_ctz(~l1);
        l2==15?offset2=0: offset2=__builtin_ctz(~l2);
        uint tpos = pos+offset-rank1(rep->btl,pos+offset);
        uint tpos2 = pos2+offset2-rank1(rep2->btl,pos2+offset2);
        unsigned char zeros = 4-__builtin_popcount(l1);
        unsigned char zeros2 = 4-__builtin_popcount(l2);
        zeros==0?i1=0:i1 = bitread(rep->tp,tpos,zeros);
        zeros2==0?i2=0:i2 = bitread(rep2->tp,tpos2,zeros2);
        if(touch(l1,l2,i1,i2)==0) return false;
    }
    return true;
}

bool superPolyMeet(MREP * rep, MREP *rep2){
    bool acc = false;
    uint pos, pos2, l;
    unsigned char l1,l2,i1,i2;//,lol,count,child, child2;
    tuple<uint,uint,uint> nodes;
    stack<tuple<uint,uint,uint>> pila;
    nodes = make_tuple(0,0,0);
    pila.push(nodes);
    while(pila.empty() != 1){
        nodes = pila.top();
        pila.pop();
        pos = get<0>(nodes);
        pos2 = get<1>(nodes);
        l = get<2>(nodes);
        l1 = bitread(rep->btl->data,pos,4);//l1=10=0101
        l2 = bitread(rep2->btl->data,pos2,4);
        unsigned char lyl = l1 & l2;
        if(lyl>0){
            if(l==rep->maxLevel) acc = true;
            else {
                for(int hijo=0;hijo<4;hijo++)
                    if((lyl>>hijo)%2==1){
                        uint posR = rank1(rep->btl,pos+hijo)*K*K;
                        uint posR2 = rank1(rep2->btl,pos2+hijo)*K*K;
                        nodes = make_tuple(posR,posR2,l+1);
                        pila.push(nodes);
                    }
            }
        }
        unsigned char offset,offset2;
        l1==15?offset=0: offset=__builtin_ctz(~l1);
        l2==15?offset2=0: offset2=__builtin_ctz(~l2);
        uint tpos = pos+offset-rank1(rep->btl,pos+offset);
        uint tpos2 = pos2+offset2-rank1(rep2->btl,pos2+offset2);
        unsigned char zeros = 4-__builtin_popcount(l1);
        unsigned char zeros2 = 4-__builtin_popcount(l2);
        zeros==0?i1=0:i1 = bitread(rep->tp,tpos,zeros);
        zeros2==0?i2=0:i2 = bitread(rep2->tp,tpos2,zeros2);
        if(touch(l1,l2,i1,i2)==0) return false;
    }
    return acc;
}

bool superPolyContains(MREP * rep, MREP *rep2){
    uint pos, pos2, l;
    unsigned char l1,l2,i1,i2;//,lol,count,child, child2;
    tuple<uint,uint,uint> nodes;
    stack<tuple<uint,uint,uint>> pila;
    nodes = make_tuple(0,0,0);
    pila.push(nodes);
    while(pila.empty() != 1){
        nodes = pila.top();
        pila.pop();
        pos = get<0>(nodes);
        pos2 = get<1>(nodes);
        l = get<2>(nodes);
        l1 = bitread(rep->btl->data,pos,4);//l1=10=0101
        l2 = bitread(rep2->btl->data,pos2,4);
        unsigned char lyl = l1 & l2;
        if(lyl>0){
            if(l==rep->maxLevel) return false;
            else {
                for(int hijo=0;hijo<4;hijo++)
                    if((lyl>>hijo)%2==1){
                        uint posR = rank1(rep->btl,pos+hijo)*K*K;
                        uint posR2 = rank1(rep2->btl,pos2+hijo)*K*K;
                        nodes = make_tuple(posR,posR2,l+1);
                        pila.push(nodes);
                    }
            }
        }
        unsigned char offset,offset2;
        l1==15?offset=0: offset=__builtin_ctz(~l1);
        l2==15?offset2=0: offset2=__builtin_ctz(~l2);
        uint tpos = pos+offset-rank1(rep->btl,pos+offset);
        uint tpos2 = pos2+offset2-rank1(rep2->btl,pos2+offset2);
        unsigned char zeros = 4-__builtin_popcount(l1);
        unsigned char zeros2 = 4-__builtin_popcount(l2);
        zeros==0?i1=0:i1 = bitread(rep->tp,tpos,zeros);
        zeros2==0?i2=0:i2 = bitread(rep2->tp,tpos2,zeros2);
        i1=15-i1;
        if(touch(l1,l2,i1,i2)==0) return false;
    }
    return true;
}

bool superPolyCovers(MREP * rep, MREP *rep2){
    bool acc = false;
    uint pos, pos2, l;
    unsigned char l1,l2,i1,i2;//,lol,count,child, child2;
    tuple<uint,uint,uint> nodes;
    stack<tuple<uint,uint,uint>> pila;
    nodes = make_tuple(0,0,0);
    pila.push(nodes);
    while(pila.empty() != 1){
        nodes = pila.top();
        pila.pop();
        pos = get<0>(nodes);
        pos2 = get<1>(nodes);
        l = get<2>(nodes);
        l1 = bitread(rep->btl->data,pos,4);//l1=10=0101
        l2 = bitread(rep2->btl->data,pos2,4);
        unsigned char lyl = l1 & l2;
        if(lyl>0){
            if(l==rep->maxLevel) acc = true;
            else {
                for(int hijo=0;hijo<4;hijo++)
                    if((lyl>>hijo)%2==1){
                        uint posR = rank1(rep->btl,pos+hijo)*K*K;
                        uint posR2 = rank1(rep2->btl,pos2+hijo)*K*K;
                        nodes = make_tuple(posR,posR2,l+1);
                        pila.push(nodes);
                    }
            }
        }
        unsigned char offset,offset2;
        l1==15?offset=0: offset=__builtin_ctz(~l1);
        l2==15?offset2=0: offset2=__builtin_ctz(~l2);
        uint tpos = pos+offset-rank1(rep->btl,pos+offset);
        uint tpos2 = pos2+offset2-rank1(rep2->btl,pos2+offset2);
        unsigned char zeros = 4-__builtin_popcount(l1);
        unsigned char zeros2 = 4-__builtin_popcount(l2);
        zeros==0?i1=0:i1 = bitread(rep->tp,tpos,zeros);
        zeros2==0?i2=0:i2 = bitread(rep2->tp,tpos2,zeros2);
        i1=15-i1;
        if(touch(l1,l2,i1,i2)==0) return false;
    }
    return acc;
}

bool superPolyOverlap(MREP * rep, MREP *rep2){
    if(polyEquals(rep,rep2)) return false;
    bool contain=true, inside=true, disjoint=true;
    bool btouch = false;
    uint pos, pos2, l;
    unsigned char l1,l2,i1,i2;//,lol,count,child, child2;
    tuple<uint,uint,uint> nodes;
    stack<tuple<uint,uint,uint>> pila;
    nodes = make_tuple(0,0,0);
    pila.push(nodes);
    while(pila.empty() != 1){
        nodes = pila.top();
        pila.pop();
        pos = get<0>(nodes);
        pos2 = get<1>(nodes);
        l = get<2>(nodes);
        l1 = bitread(rep->btl->data,pos,4);//l1=10=0101
        l2 = bitread(rep2->btl->data,pos2,4);
        unsigned char lyl = l1 & l2;
        if(lyl>0){
            if(l==rep->maxLevel) btouch = true;
            else {
                for(int hijo=0;hijo<4;hijo++)
                    if((lyl>>hijo)%2==1){
                        uint posR = rank1(rep->btl,pos+hijo)*K*K;
                        uint posR2 = rank1(rep2->btl,pos2+hijo)*K*K;
                        nodes = make_tuple(posR,posR2,l+1);
                        pila.push(nodes);
                    }
            }
        }
        unsigned char offset,offset2;
        l1==15?offset=0: offset=__builtin_ctz(~l1);
        l2==15?offset2=0: offset2=__builtin_ctz(~l2);
        uint tpos = pos+offset-rank1(rep->btl,pos+offset);
        uint tpos2 = pos2+offset2-rank1(rep2->btl,pos2+offset2);
        unsigned char zeros = 4-__builtin_popcount(l1);
        unsigned char zeros2 = 4-__builtin_popcount(l2);
        zeros==0?i1=0:i1 = bitread(rep->tp,tpos,zeros);
        zeros2==0?i2=0:i2 = bitread(rep2->tp,tpos2,zeros2);
        if(touch(l1,l2,i1,i2)==0) disjoint = false;
        unsigned char iA=15-i1;
        if(touch(l1,l2,iA,i2)==0) contain = false;
        iA=15-i2;
        if(touch(l2,l1,iA,i1)==0) inside = false;

        if(btouch && !disjoint && !contain && !inside) return true;
    }
    if(!btouch || disjoint || contain || inside) return false;
    return true;
}

//------------------------------------DESDE ACA MODIFICACIONES RTORRES

uint childXY(uint x, uint y, uint dim)
{
    uint output = (y / dim) * K;
    output += (x / dim);
    return output;
}

uint checkLink(MREP *rep, uint x, uint y)
{
    uint actual = 0, level = 0, x1 = 0, y1 = 0;
    uint x2 = rep->numberOfNodes, y2 = rep->numberOfNodes;

    while (level <= rep->maxLevel)
    {
        uint hijo = childXY(x - x1, y - y1, (x2 - x1) / K);
        if (bitget(rep->btl->data, actual + hijo) == 1)
        {
            actual = rank1(rep->btl, actual + hijo) * K * K;
            uint dim = (x2 - x1) / K;
            y1 = y1 + (hijo / K) * dim;
            y2 = y1 + dim;
            x1 = x1 + dim * (hijo % K);
            x2 = x1 + dim;
        }
        else
            return 0;
        level++;
    }
    return 1;
}

bool callerPolyDisjoint(MREP *rep, MREP *rep2)
{
    uint pos, pos2, l;
    tuple<uint, uint, uint> nodes;
    stack<tuple<uint, uint, uint>> pila;
    nodes = make_tuple(0, 0, 0);
    pila.push(nodes);
    while (pila.empty() != 1)
    {
        nodes = pila.top();
        pila.pop();
        pos = get<0>(nodes);
        pos2 = get<1>(nodes);
        l = get<2>(nodes);
        for (int hijo = 0; hijo < K * K; hijo++)
        {
            if (bitget(rep->btl->data, pos + hijo) == 1 && bitget(rep2->btl->data, pos2 + hijo) == 1)
            {
                if (l < rep->maxLevel)
                {
                    uint posR = rank1(rep->btl, pos + hijo) * K * K;
                    uint posR2 = rank1(rep2->btl, pos2 + hijo) * K * K;
                    nodes = make_tuple(posR, posR2, l + 1);
                    pila.push(nodes);
                }
                else
                    return false;
            }
            else if (bitget(rep->btl->data, pos + hijo) == 1 && bitget(rep2->btl->data, pos2 + hijo) == 0)
            {
                uint tpos = pos2 + hijo - rank1(rep2->btl, pos2 + hijo);
                if (bitget(rep2->tp, tpos) == 1)
                    return false;
            }
            else if (bitget(rep->btl->data, pos + hijo) == 0 && bitget(rep2->btl->data, pos2 + hijo) == 1)
            {
                uint tpos = pos + hijo - rank1(rep->btl, pos + hijo);
                if (bitget(rep->tp, tpos) == 1)
                    return false;
            }
            else
            {
                uint tpos = pos + hijo - rank1(rep->btl, pos + hijo);
                uint tpos2 = pos2 + hijo - rank1(rep2->btl, pos2 + hijo);
                if (bitget(rep->tp, tpos) == 1 && bitget(rep2->tp, tpos2) == 1)
                    return false;
            }
        }
    }
    return true;
    // return polyDisjoint(rep, rep2, 0, 0, 0);
}

// bool polyDisjoint(MREP * rep, MREP * rep2, uint pos, uint pos2, uint l){
//     bool acc = true;
//     for(int hijo=0;hijo<K*K;hijo++){
//         if(bitget(rep->btl->data,pos+hijo)==1 && bitget(rep2->btl->data,pos2+hijo)==1){
//             if(l<rep->maxLevel){
//                 uint posR = rank1(rep->btl,pos+hijo)*K*K;
//                 uint posR2 = rank1(rep2->btl,pos2+hijo)*K*K;
//                 acc = acc && polyDisjoint(rep, rep2, posR, posR2, l+1);
//                 if(!acc) return false;
//             }
//             else return false;
//         }
//         else if(bitget(rep->btl->data,pos+hijo)==1 && bitget(rep2->btl->data,pos2+hijo)==0){
//             uint tpos = pos2+hijo-rank1(rep2->btl,pos2+hijo);
//             if(bitget(rep2->tp,tpos)==1) return false;
//         }
//         else if(bitget(rep->btl->data,pos+hijo)==0 && bitget(rep2->btl->data,pos2+hijo)==1){
//             uint tpos = pos+hijo-rank1(rep->btl,pos+hijo);
//             if(bitget(rep->tp,tpos)==1) return false;
//         }
//         else {
//             uint tpos = pos+hijo-rank1(rep->btl,pos+hijo);
//             uint tpos2 = pos2+hijo-rank1(rep2->btl,pos2+hijo);
//             if(bitget(rep->tp,tpos)==1 && bitget(rep2->tp,tpos2)==1) return false;
//         }
//     }
//     return acc;
// }

bool callerPolyMeet(MREP *rep, MREP *rep2)
{
    bool acc = false;
    uint pos, pos2, l;
    tuple<uint, uint, uint> nodes;
    stack<tuple<uint, uint, uint>> pila;
    nodes = make_tuple(0, 0, 0);
    pila.push(nodes);
    while (pila.empty() != 1)
    {
        nodes = pila.top();
        pila.pop();
        pos = get<0>(nodes);
        pos2 = get<1>(nodes);
        l = get<2>(nodes);
        for (int hijo = 0; hijo < K * K; hijo++)
        {
            if (bitget(rep->btl->data, pos + hijo) == 1 && bitget(rep2->btl->data, pos2 + hijo) == 1)
            {
                if (l < rep->maxLevel)
                {
                    uint posR = rank1(rep->btl, pos + hijo) * K * K;
                    uint posR2 = rank1(rep2->btl, pos2 + hijo) * K * K;
                    nodes = make_tuple(posR, posR2, l + 1);
                    pila.push(nodes);
                }
                else
                    acc = true;
            }
            else if (bitget(rep->btl->data, pos + hijo) == 1 && bitget(rep2->btl->data, pos2 + hijo) == 0)
            {
                uint tpos = pos2 + hijo - rank1(rep2->btl, pos2 + hijo);
                if (bitget(rep2->tp, tpos) == 1)
                    return false;
            }
            else if (bitget(rep->btl->data, pos + hijo) == 0 && bitget(rep2->btl->data, pos2 + hijo) == 1)
            {
                uint tpos = pos + hijo - rank1(rep->btl, pos + hijo);
                if (bitget(rep->tp, tpos) == 1)
                    return false;
            }
            else
            {
                uint tpos = pos + hijo - rank1(rep->btl, pos + hijo);
                uint tpos2 = pos2 + hijo - rank1(rep2->btl, pos2 + hijo);
                if (bitget(rep->tp, tpos) == 1 && bitget(rep2->tp, tpos2) == 1)
                    return false;
            }
        }
    }
    return acc;
    //    bool interInter = false;
    //    bool pm = polyMeet(rep, rep2, 0, 0, 0, &interInter);
    //    return pm && interInter;
}

// bool polyMeet(MREP * rep, MREP *rep2, uint pos, uint pos2, uint l, bool * II){
//     bool acc = true;
//     for(int hijo=0;hijo<K*K;hijo++){
//         if(bitget(rep->btl->data,pos+hijo)==1 && bitget(rep2->btl->data,pos2+hijo)==1){
//             if(l<rep->maxLevel){
//                 uint posR = rank1(rep->btl,pos+hijo)*K*K;
//                 uint posR2 = rank1(rep2->btl,pos2+hijo)*K*K;
//                 acc = acc && polyMeet(rep, rep2, posR, posR2, l+1, II);
//                 if(!acc) return false;
//             }
//             else *II = true;
//         }
//         else if(bitget(rep->btl->data,pos+hijo)==1 && bitget(rep2->btl->data,pos2+hijo)==0){
//             uint tpos = pos2+hijo-rank1(rep2->btl,pos2+hijo);
//             if(bitget(rep2->tp,tpos)==1) return false;
//         }
//         else if(bitget(rep->btl->data,pos+hijo)==0 && bitget(rep2->btl->data,pos2+hijo)==1){
//             uint tpos = pos+hijo-rank1(rep->btl,pos+hijo);
//             if(bitget(rep->tp,tpos)==1) return false;
//         }
//         else {
//             uint tpos = pos+hijo-rank1(rep->btl,pos+hijo);
//             uint tpos2 = pos2+hijo-rank1(rep2->btl,pos2+hijo);
//             if(bitget(rep->tp,tpos)==1 && bitget(rep2->tp,tpos2)==1) return false;
//         }
//     }
//     return acc;
// }

bool callerPolyContains(MREP *rep, MREP *rep2)
{
    uint pos, pos2, l;
    tuple<uint, uint, uint> nodes;
    stack<tuple<uint, uint, uint>> pila;
    nodes = make_tuple(0, 0, 0);
    pila.push(nodes);
    while (pila.empty() != 1)
    {
        nodes = pila.top();
        pila.pop();
        pos = get<0>(nodes);
        pos2 = get<1>(nodes);
        l = get<2>(nodes);
        for (int hijo = 0; hijo < K * K; hijo++)
        {
            if (bitget(rep->btl->data, pos + hijo) == 1 && bitget(rep2->btl->data, pos2 + hijo) == 1)
            {
                if (l < rep->maxLevel)
                {
                    uint posR = rank1(rep->btl, pos + hijo) * K * K;
                    uint posR2 = rank1(rep2->btl, pos2 + hijo) * K * K;
                    nodes = make_tuple(posR, posR2, l + 1);
                    pila.push(nodes);
                }
                else
                    return false;
            }
            else if (bitget(rep->btl->data, pos + hijo) == 1 && bitget(rep2->btl->data, pos2 + hijo) == 0)
            {
                uint tpos = pos2 + hijo - rank1(rep2->btl, pos2 + hijo);
                if (bitget(rep2->tp, tpos) == 1)
                    return false;
            }
            else if (bitget(rep->btl->data, pos + hijo) == 0 && bitget(rep2->btl->data, pos2 + hijo) == 1)
            {
                uint tpos = pos + hijo - rank1(rep->btl, pos + hijo);
                if (bitget(rep->tp, tpos) == 0)
                    return false;
            }
            else
            {
                uint tpos = pos + hijo - rank1(rep->btl, pos + hijo);
                uint tpos2 = pos2 + hijo - rank1(rep2->btl, pos2 + hijo);
                if (bitget(rep->tp, tpos) == 0 && bitget(rep2->tp, tpos2) == 1)
                    return false;
            }
        }
    }
    return true;
    // return polyContains(rep, rep2, 0, 0, 0);
}

// bool polyContains(MREP * rep, MREP *rep2, uint pos, uint pos2, uint l){
//     bool acc = true;
//     for(int hijo=0;hijo<K*K;hijo++){
//         if(bitget(rep->btl->data,pos+hijo)==1 && bitget(rep2->btl->data,pos2+hijo)==1){
//             if(l<rep->maxLevel){
//                 uint posR = rank1(rep->btl,pos+hijo)*K*K;
//                 uint posR2 = rank1(rep2->btl,pos2+hijo)*K*K;
//                 acc = acc && polyContains(rep, rep2, posR, posR2, l+1);
//                 if(!acc) return acc;
//             }
//             else return false;
//         }
//         else if(bitget(rep->btl->data,pos+hijo)==1 && bitget(rep2->btl->data,pos2+hijo)==0){
//             uint tpos = pos2+hijo-rank1(rep2->btl,pos2+hijo);
//             if(bitget(rep2->tp,tpos)==1) return false;
//         }
//         else if(bitget(rep->btl->data,pos+hijo)==0 && bitget(rep2->btl->data,pos2+hijo)==1){
//             uint tpos = pos+hijo-rank1(rep->btl,pos+hijo);
//             if(bitget(rep->tp,tpos)==0) return false;
//         }
//         else {
//             uint tpos = pos+hijo-rank1(rep->btl,pos+hijo);
//             uint tpos2 = pos2+hijo-rank1(rep2->btl,pos2+hijo);
//             if(bitget(rep->tp,tpos)==0 && bitget(rep2->tp,tpos2)==1) return false;
//         }
//     }
//     return acc;
// }




bool callerPolyCovers(MREP *rep, MREP *rep2)
{
        assert(rep != nullptr);
        assert(rep2 != nullptr);
        assert(rep->btl != nullptr);
        assert(rep2->btl != nullptr);
        assert(rep->btl->data != nullptr);
        assert(rep2->btl->data != nullptr);
        assert(rep->btl->Rs != nullptr);
        assert(rep2->btl->Rs != nullptr);
        assert(rep->tp != nullptr);
        assert(rep2->tp != nullptr);
    bool acc = false;
    uint pos, pos2, l;
    tuple<uint, uint, uint> nodes;
    stack<tuple<uint, uint, uint>> pila;
    nodes = make_tuple(0, 0, 0);
    pila.push(nodes);
    while (pila.empty() != 1)
    {
        nodes = pila.top();
        pila.pop();
        pos = get<0>(nodes);
        pos2 = get<1>(nodes);
        l = get<2>(nodes);
        
        for (int hijo = 0; hijo < K * K; hijo++)
        {
            assert(pos + hijo < rep->btl_len);
            assert(pos2 + hijo < rep2->btl_len);
            if (bitget(rep->btl->data, pos + hijo) == 1 && bitget(rep2->btl->data, pos2 + hijo) == 1)
            {
                if (l < rep->maxLevel)
                {
                    uint posR = rank1(rep->btl, pos + hijo) * K * K;
                    uint posR2 = rank1(rep2->btl, pos2 + hijo) * K * K;
                    nodes = make_tuple(posR, posR2, l + 1);
                    pila.push(nodes);
                }
                else
                    acc = true;
            }
            else if (bitget(rep->btl->data, pos + hijo) == 1 && bitget(rep2->btl->data, pos2 + hijo) == 0)
            {
                uint tpos = pos2 + hijo - rank1(rep2->btl, pos2 + hijo);
                if (bitget(rep2->tp, tpos) == 1)
                    return false;
            }
            else if (bitget(rep->btl->data, pos + hijo) == 0 && bitget(rep2->btl->data, pos2 + hijo) == 1)
            {
                uint tpos = pos + hijo - rank1(rep->btl, pos + hijo);
                if (bitget(rep->tp, tpos) == 0)
                    return false;
            }
            else
            {
                uint tpos = pos + hijo - rank1(rep->btl, pos + hijo);
                uint tpos2 = pos2 + hijo - rank1(rep2->btl, pos2 + hijo);
                if (bitget(rep->tp, tpos) == 0 && bitget(rep2->tp, tpos2) == 1)
                    return false;
            }
        }
    }
    return acc;
    // if(polyEquals(rep, rep2)) return false;
    // return polyCovers(rep, rep2, 0, 0, 0);
}


// bool polyCovers(MREP * rep, MREP *rep2, uint pos, uint pos2, uint l){
//     bool acc = true;
//     for(int hijo=0;hijo<K*K;hijo++){
//         if(bitget(rep->btl->data,pos+hijo)==1 && bitget(rep2->btl->data,pos2+hijo)==1){
//             if(l<rep->maxLevel){
//                 uint posR = rank1(rep->btl,pos+hijo)*K*K;
//                 uint posR2 = rank1(rep2->btl,pos2+hijo)*K*K;
//                 acc = acc && polyCovers(rep, rep2, posR, posR2, l+1);
//                 if(!acc) return acc;
//             }
//             else return true;
//         }
//         else if(bitget(rep->btl->data,pos+hijo)==1 && bitget(rep2->btl->data,pos2+hijo)==0){
//             uint tpos = pos2+hijo-rank1(rep2->btl,pos2+hijo);
//             if(bitget(rep2->tp,tpos)==1) return false;
//         }
//         else if(bitget(rep->btl->data,pos+hijo)==0 && bitget(rep2->btl->data,pos2+hijo)==1){
//             uint tpos = pos+hijo-rank1(rep->btl,pos+hijo);
//             if(bitget(rep->tp,tpos)==0) return false;
//         }
//         else {
//             uint tpos = pos+hijo-rank1(rep->btl,pos+hijo);
//             uint tpos2 = pos2+hijo-rank1(rep2->btl,pos2+hijo);
//             if(bitget(rep->tp,tpos)==0 && bitget(rep2->tp,tpos2)==1) return false;
//         }
//     }
//     return acc;
// }

bool interiorPoint(MREP *rep, uint pos, uint l)
{
    for (int hijo = 0; hijo < K * K; hijo++)
    {
        if (bitget(rep->btl->data, pos + hijo) == 0)
        {
            uint tpos = pos + hijo - rank1(rep->btl, pos + hijo);
            if (bitget(rep->tp, tpos) == 1)
                return true;
        }
        else
        {
            if (l < rep->maxLevel)
            {
                uint posR = rank1(rep->btl, pos + hijo) * K * K;
                return interiorPoint(rep, posR, l + 1);
            }
        }
    }
    return false;
}

/*bool callerPolyOverlap(MREP * rep, MREP *rep2){
    if(polyEquals(rep,rep2)) return false;
    if(callerPolyCovers(rep,rep2)) return false;
    if(callerPolyCovers(rep2,rep)) return false;
    if(callerPolyContains(rep,rep2)) return false;
    if(callerPolyContains(rep2,rep)) return false;
    if(callerPolyDisjoint(rep,rep2)) return false;
    if(callerPolyMeet(rep,rep2)) return false;
    return true;
}*/

// Matriz output: I-B-E

bool callerPolyOverlap(MREP *rep, MREP *rep2)
{
    //    if(polyEquals(rep,rep2)) return false;
    //    if(callerPolyCovers(rep,rep2)) return false;
    //    if(callerPolyCovers(rep2,rep)) return false;
    //    if(callerPolyContains(rep,rep2)) return false;
    //    if(callerPolyContains(rep2,rep)) return false;
    //    if(callerPolyDisjoint(rep,rep2)) return false;
    //    if(callerPolyMeet(rep,rep2)) return false;
    //    return true;

    if (polyEquals(rep, rep2))
        return false;
    bool cover = true, coverby = true, contain = true, inside = true, disjoint = true, meet = true;
    bool touch = false;
    if (polyEquals(rep, rep2))
        return false;
    uint pos, pos2, l;
    tuple<uint, uint, uint> nodes;
    stack<tuple<uint, uint, uint>> pila;
    nodes = make_tuple(0, 0, 0);
    pila.push(nodes);
    while (pila.empty() != 1)
    {
        nodes = pila.top();
        pila.pop();
        pos = get<0>(nodes);
        pos2 = get<1>(nodes);
        l = get<2>(nodes);
        for (int hijo = 0; hijo < K * K; hijo++)
        {
            if (bitget(rep->btl->data, pos + hijo) == 1 && bitget(rep2->btl->data, pos2 + hijo) == 1)
            {
                if (l < rep->maxLevel)
                {
                    uint posR = rank1(rep->btl, pos + hijo) * K * K;
                    uint posR2 = rank1(rep2->btl, pos2 + hijo) * K * K;
                    nodes = make_tuple(posR, posR2, l + 1);
                    pila.push(nodes);
                }
                else
                {
                    disjoint = false;
                    touch = true;
                    contain = false;
                    inside = false;
                }
            }
            else if (bitget(rep->btl->data, pos + hijo) == 1 && bitget(rep2->btl->data, pos2 + hijo) == 0)
            {
                uint tpos = pos2 + hijo - rank1(rep2->btl, pos2 + hijo);
                if (bitget(rep2->tp, tpos) == 1)
                {
                    disjoint = false;
                    meet = false;
                    contain = false;
                    cover = false;
                }
                else
                {
                    inside = false;
                    coverby = false;
                }
            }
            else if (bitget(rep->btl->data, pos + hijo) == 0 && bitget(rep2->btl->data, pos2 + hijo) == 1)
            {
                uint tpos = pos + hijo - rank1(rep->btl, pos + hijo);
                if (bitget(rep->tp, tpos) == 1)
                {
                    disjoint = false;
                    meet = false;
                    inside = false;
                    coverby = false;
                }
                else
                {
                    contain = false;
                    cover = false;
                }
            }
            else
            {
                uint tpos = pos + hijo - rank1(rep->btl, pos + hijo);
                uint tpos2 = pos2 + hijo - rank1(rep2->btl, pos2 + hijo);
                if (bitget(rep->tp, tpos) == 1 && bitget(rep2->tp, tpos2) == 1)
                {
                    disjoint = false;
                    meet = false;
                }
                else if (bitget(rep->tp, tpos) == 0 && bitget(rep2->tp, tpos2) == 1)
                {
                    contain = false;
                    cover = false;
                }
                else if (bitget(rep->tp, tpos) == 1 && bitget(rep2->tp, tpos2) == 0)
                {
                    inside = false;
                    coverby = false;
                }
            }
            if (!(meet || disjoint || cover || coverby || contain || inside))
                return true;
        }
    }
    meet = meet && touch;
    coverby = coverby && touch;
    if (meet || disjoint || cover || coverby || contain || inside)
        return false;
    else
        return true;
}

/*
bool callerPolyOverlap(MREP *rep, MREP *rep2)
{
    if (polyEquals(rep, rep2))
        return false;
    bool cover = true, coverby = true, contain = true, inside = true, disjoint = true, meet = true;
    bool touch = false;
    if (polyEquals(rep, rep2))
        return false;

    uint pos, pos2, l;

    // límites para tp
    uint limite_tp_rep = rep->bt_len - rank1(rep->btl, rep->bt_len - 1);
    uint limite_tp_rep2 = rep2->bt_len - rank1(rep2->btl, rep2->bt_len - 1);

    tuple<uint, uint, uint> nodes;
    stack<tuple<uint, uint, uint>> pila;
    nodes = make_tuple(0, 0, 0);
    pila.push(nodes);

    while (pila.empty() != 1)
    {
        nodes = pila.top();
        pila.pop();
        pos = get<0>(nodes);
        pos2 = get<1>(nodes);
        l = get<2>(nodes);

        for (int hijo = 0; hijo < K * K; hijo++)
        {
            // 🔴 CHECK 1: acceso a btl
            if (pos + hijo >= rep->bt_len || pos2 + hijo >= rep2->bt_len)
            {
                cout << "CHECK 1 ERROR btl: pos+hijo=" << pos + hijo
                     << " limite=" << rep->bt_len
                     << " | pos2+hijo=" << pos2 + hijo
                     << " limite2=" << rep2->bt_len
                     << " l=" << l << endl;
                return false;
            }

            if (bitget(rep->btl->data, pos + hijo) == 1 && bitget(rep2->btl->data, pos2 + hijo) == 1)
            {
                if (l < rep->maxLevel)
                {
                    uint posR = rank1(rep->btl, pos + hijo) * K * K;
                    uint posR2 = rank1(rep2->btl, pos2 + hijo) * K * K;

                    // 🔴 CHECK 2: acceso futuro a btl
                    if (posR >= rep->bt_len || posR2 >= rep2->bt_len)
                    {
                        cout << "CHECK 2 ERROR posR: " << posR << " limite=" << rep->bt_len
                             << " | posR2=" << posR2 << " limite2=" << rep2->bt_len
                             << " l=" << l << endl;
                        return false;
                    }

                    nodes = make_tuple(posR, posR2, l + 1);
                    pila.push(nodes);
                }
                else
                {
                    disjoint = false;
                    touch = true;
                    contain = false;
                    inside = false;
                }
            }
            else if (bitget(rep->btl->data, pos + hijo) == 1 && bitget(rep2->btl->data, pos2 + hijo) == 0)
            {
                uint tpos = pos2 + hijo - rank1(rep2->btl, pos2 + hijo);

                // 🔴 CHECK 3: acceso a tp rep2
                if (tpos >= limite_tp_rep2)
                {
                    cout << "CHECK 3 ERROR tp rep2: tpos=" << tpos
                         << " limite=" << limite_tp_rep2
                         << " pos2=" << pos2
                         << " hijo=" << hijo
                         << " l=" << l << endl;
                    return false;
                }

                if (bitget(rep2->tp, tpos) == 1)
                {
                    disjoint = false;
                    meet = false;
                    contain = false;
                    cover = false;
                }
                else
                {
                    inside = false;
                    coverby = false;
                }
            }
            else if (bitget(rep->btl->data, pos + hijo) == 0 && bitget(rep2->btl->data, pos2 + hijo) == 1)
            {
                uint tpos = pos + hijo - rank1(rep->btl, pos + hijo);

                // 🔴 CHECK 4: acceso a tp rep
                if (tpos >= limite_tp_rep)
                {
                    cout << "CHECK 4 ERROR tp rep: tpos=" << tpos
                         << " limite=" << limite_tp_rep
                         << " pos=" << pos
                         << " hijo=" << hijo
                         << " l=" << l << endl;
                    return false;
                }

                if (bitget(rep->tp, tpos) == 1)
                {
                    disjoint = false;
                    meet = false;
                    inside = false;
                    coverby = false;
                }
                else
                {
                    contain = false;
                    cover = false;
                }
            }
            else
            {
                uint tpos = pos + hijo - rank1(rep->btl, pos + hijo);
                uint tpos2 = pos2 + hijo - rank1(rep2->btl, pos2 + hijo);

                // 🔴 CHECK 5: ambos tp
                if (tpos >= limite_tp_rep)
                {
                    cout << " CHECK 5 ERROR tp rep: tpos=" << tpos
                         << " limite=" << limite_tp_rep
                         << " pos=" << pos
                         << " hijo=" << hijo
                         << " l=" << l << endl;
                    return false;
                }

                if (tpos2 >= limite_tp_rep2)
                {
                    cout << "CHECK 6 ERROR tp rep2: tpos2=" << tpos2
                         << " limite=" << limite_tp_rep2
                         << " pos2=" << pos2
                         << " hijo=" << hijo
                         << " l=" << l << endl;
                    return false;
                }

                if (bitget(rep->tp, tpos) == 1 && bitget(rep2->tp, tpos2) == 1)
                {
                    disjoint = false;
                    meet = false;
                }
                else if (bitget(rep->tp, tpos) == 0 && bitget(rep2->tp, tpos2) == 1)
                {
                    contain = false;
                    cover = false;
                }
                else if (bitget(rep->tp, tpos) == 1 && bitget(rep2->tp, tpos2) == 0)
                {
                    inside = false;
                    coverby = false;
                }
            }

            if (!(meet || disjoint || cover || coverby || contain || inside))
                return true;
        }
    }

    meet = meet && touch;
    coverby = coverby && touch;

    if (meet || disjoint || cover || coverby || contain || inside)
        return false;
    else
        return true;
}*/

/*
bool callerPolyOverlap(MREP * rep, MREP *rep2){
    if(polyEquals(rep,rep2)) return false;
    bool * output = (bool *) malloc(sizeof(bool)*4);
    for(int i=0;i<4;i++) output[i]=false;
    uint pos, pos2, l;
    tuple<uint,uint,uint> nodes;
    stack<tuple<uint,uint,uint>> pila;
    nodes = make_tuple(0,0,0);
    pila.push(nodes);
    while(pila.empty() != 1 && !(output[0] && output[1] && output[2] && output[3])){
        nodes = pila.top();
        pila.pop();
        pos = get<0>(nodes);
        pos2 = get<1>(nodes);
        l = get<2>(nodes);
        for(int hijo=0;hijo<K*K;hijo++){
            if(bitget(rep->btl->data,pos+hijo)==1 && bitget(rep2->btl->data,pos2+hijo)==1){
                if(l<rep->maxLevel){
                    uint posR = rank1(rep->btl,pos+hijo)*K*K;
                    uint posR2 = rank1(rep2->btl,pos2+hijo)*K*K;
                    nodes = make_tuple(posR,posR2,l+1);
                    pila.push(nodes);
                }
                else {
                    output[0]=true;
                    if(output[1] && output[2] && output[3]) break;
                }
            }
            else if(bitget(rep->btl->data,pos+hijo)==1 && bitget(rep2->btl->data,pos2+hijo)==0){
                uint tpos = pos2+hijo-rank1(rep2->btl,pos2+hijo);
                if(bitget(rep2->tp,tpos)==1){
                    output[1]=true;
                    if(!output[3]){
                        if(l<rep->maxLevel){
                            uint posR = rank1(rep->btl,pos+hijo)*K*K;
                            output[3] = interiorPoint(rep,posR,l+1);
                            if(output[0] && output[2] && output[3]) break;
                        }
                    }
                    else if(output[0] && output[2] && output[3]) break;
                }
            }
            else if(bitget(rep->btl->data,pos+hijo)==0 && bitget(rep2->btl->data,pos2+hijo)==1){
                uint tpos = pos+hijo-rank1(rep->btl,pos+hijo);
                if(bitget(rep->tp,tpos)==1){
                    output[2]=true;
                    if(!output[3]){
                        if(l<rep->maxLevel){
                            uint posR2 = rank1(rep2->btl,pos2+hijo)*K*K;
                            output[3] = interiorPoint(rep2,posR2,l+1);
                            if(output[0] && output[1] && output[3]) break;
                        }
                    }
                    else if(output[0] && output[1] && output[3]) break;
                }
            }
            else {
                uint tpos = pos+hijo-rank1(rep->btl,pos+hijo);
                uint tpos2 = pos2+hijo-rank1(rep2->btl,pos2+hijo);
                if(bitget(rep->tp,tpos)==1 && bitget(rep2->tp,tpos2)==1){
                    output[3]=true;
                    if(output[0] && output[1] && output[2]) break;
                }
            }
        }
    }
    for(int i=0;i<4;i++) if(!output[i]) return false;
    return true;
//    if(polyEquals(rep,rep2)) return false;
//    bool * output = (bool *) malloc(sizeof(bool)*4);
//    for(int i=0;i<4;i++) output[i]=false;
//    polyOverlap(rep, rep2, 0, 0, 0, output);
//    for(int i=0;i<4;i++) if(!output[i]) return false;
//    return true;
}
*/
// output - matriz de AXB, orden borde-interior.
// void polyOverlap(MREP * rep, MREP *rep2, uint pos, uint pos2, uint l, bool * output){
//     for(int hijo=0;hijo<K*K;hijo++){
//         if(bitget(rep->btl->data,pos+hijo)==1 && bitget(rep2->btl->data,pos2+hijo)==1){
//             if(l<rep->maxLevel){
//                 uint posR = rank1(rep->btl,pos+hijo)*K*K;
//                 uint posR2 = rank1(rep2->btl,pos2+hijo)*K*K;
//                 polyOverlap(rep, rep2, posR, posR2, l+1, output);
//             }
//             else {
//                 output[0]=true;
//                 if(output[1] && output[2] && output[3]) return;
//             }
//         }
//         else if(bitget(rep->btl->data,pos+hijo)==1 && bitget(rep2->btl->data,pos2+hijo)==0){
//             uint tpos = pos2+hijo-rank1(rep2->btl,pos2+hijo);
//             if(bitget(rep2->tp,tpos)==1){
//                 output[1]=true;
//                 if(!output[3]){
//                     if(l<rep->maxLevel){
//                         uint posR = rank1(rep->btl,pos+hijo)*K*K;
//                         output[3] = interiorPoint(rep,posR,l+1);
//                         if(output[0] && output[2] && output[3]) return;
//                     }
//                 }
//                 else if(output[0] && output[2] && output[3]) return;
//             }
//         }
//         else if(bitget(rep->btl->data,pos+hijo)==0 && bitget(rep2->btl->data,pos2+hijo)==1){
//             uint tpos = pos+hijo-rank1(rep->btl,pos+hijo);
//             if(bitget(rep->tp,tpos)==1){
//                 output[2]=true;
//                 if(!output[3]){
//                     if(l<rep->maxLevel){
//                         uint posR2 = rank1(rep2->btl,pos2+hijo)*K*K;
//                         output[3] = interiorPoint(rep2,posR2,l+1);
//                         if(output[0] && output[1] && output[3]) return;
//                     }
//                 }
//                 else if(output[0] && output[1] && output[3]) return;;
//             }
//         }
//         else {
//             uint tpos = pos+hijo-rank1(rep->btl,pos+hijo);
//             uint tpos2 = pos2+hijo-rank1(rep2->btl,pos2+hijo);
//             if(bitget(rep->tp,tpos)==1 && bitget(rep2->tp,tpos2)==1){
//                 output[3]=true;
//                 if(output[0] && output[1] && output[2]) return;
//             }
//         }
//     }
// }

bool polyEquals(MREP *rep, MREP *rep2)
{
    if (rep->btl_len != rep2->btl_len || rep->bt_len != rep2->bt_len || rep->bp_len != rep2->bp_len)
        return false;
    for (int i = 0; i < rep->btl_len / W + 1; i++)
        if (rep->btl->data[i] != rep2->btl->data[i])
            return false;
    for (int i = 0; i < rep->bp_len / W + 1; i++)
        if (rep->tp[i] != rep2->tp[i])
            return false;
    return true;
}

// output is a bool array
// output[0] -> Interiors intersects
// output[1] -> A.Interior with B.border intersects
// output[2] -> A.Border with B.Interior intersects
// output[3] -> Borders intersects
// Cover, Coveredby, Contains, Inside and Overlap can be answer all by only this call, depending on the OUTPUT result.
bool *polyInters(MREP *rep, MREP *rep2, uint pos, uint pos2, uint l)
{
    bool *output = (bool *)malloc(sizeof(bool) * 4);
    for (int i = 0; i < 4; i++)
        output[i] = false;
    for (int hijo = 0; hijo < K * K; hijo++)
    {
        if (bitget(rep->btl->data, pos + hijo) == 1 && bitget(rep2->btl->data, pos2 + hijo) == 1)
        {
            if (l < rep->maxLevel)
            {
                uint posR = rank1(rep->btl, pos + hijo) * K * K;
                uint posR2 = rank1(rep2->btl, pos2 + hijo) * K * K;
                bool *acc = polyInters(rep, rep2, posR, posR2, l + 1);
                for (int j = 0; j < 4; j++)
                    output[j] = output[j] || acc[j];
            }
            else
                output[3] = true;
        }
        else if (bitget(rep->btl->data, pos + hijo) == 1 && bitget(rep2->btl->data, pos2 + hijo) == 0)
        {
            uint tpos = pos2 + hijo - rank1(rep2->btl, pos2 + hijo);
            if (bitget(rep2->tp, tpos) == 1)
                output[2] = true;
        }
        else if (bitget(rep->btl->data, pos + hijo) == 0 && bitget(rep2->btl->data, pos2 + hijo) == 1)
        {
            uint tpos = pos + hijo - rank1(rep->btl, pos + hijo);
            if (bitget(rep->tp, tpos) == 1)
                output[1] = true;
        }
        else
        {
            uint tpos = pos + hijo - rank1(rep->btl, pos + hijo);
            uint tpos2 = pos2 + hijo - rank1(rep2->btl, pos2 + hijo);
            if (bitget(rep->tp, tpos) == 1 && bitget(rep2->tp, tpos2) == 1)
                output[0] = true;
        }
    }
    return output;
}

uint countZeros(MREP *rep, uint pos, uint l)
{
    uint sum = 0;
    for (int i = 0; i < K * K; i++)
    {
        if (bitget(rep->btl->data, pos + i) == 0)
        {
            sum++;
        }
        else if (l < rep->maxLevel)
        {
            uint posR = rank1(rep->btl, pos + i) * K * K;
            sum = sum + countZeros(rep, posR, l + 1);
        }
    }
    return sum;
}
//------------GG-------------------
// Función que verifica si un punto está dentro de un polígono
/*

*/
/*


    int PointInsidePolygon(Point punto, Point poligono[], int n)
{
    int i, j, c = 0;
    for (i = 0, j = n - 1; i < n; j = i++)
    {
        if ((((poligono[i].y <= punto.y) && (punto.y < poligono[j].y)) ||
             ((poligono[j].y <= punto.y) && (punto.y < poligono[i].y))) &&
            (punto.x < (poligono[j].x - poligono[i].x) * (punto.y - poligono[i].y) /
                               (poligono[j].y - poligono[i].y + 1e-9) +
                           poligono[i].x))
            c = !c;
    }
    return c;
}
int PointInsidePolygon(Point punto, Point poligono[], int n) {
    int count = 0;

    for (int i = 0; i < n; i++) {
        Point p1 = poligono[i];
        Point p2 = poligono[(i + 1) % n];

        if ((punto.y > std::min(p1.y, p2.y)) &&
            (punto.y <= std::max(p1.y, p2.y)) &&
            (punto.x <= std::max(p1.x, p2.x))) {
            double xIntersect = (punto.y - p1.y) * (p2.x - p1.x) / (p2.y - p1.y + 1e-9) + p1.x;
            if (p1.x == p2.x || punto.x <= xIntersect) {
                count++;
            }
        }
    }

    return count % 2 == 1 ? 1 : 0;
}
    nt PointInsidePolygon(Point punto, Point poligono[], int n) {
    if (n < 3) return 0; // No es un polígono

    Point extremo = {1000000000, punto.y}; // rayo a la derecha
    int count = 0;

    for (int i = 0; i < n; ++i) {
        Point a = poligono[i];
        Point b = poligono[(i + 1) % n];

        if (doIntersect(a, b, punto, extremo)) {
            if (orientation(a, punto, b) == 0)
                return onSegment(a, punto, b);
            count++;
        }
    }

    return (count % 2 == 1); // 1 si está dentro, 0 si no
}

*/
int PointInsidePolygon(Point punto, Point poligono[], int n) {
    int i, j, dentro = 0;
    for (i = 0, j = n - 1; i < n; j = i++) {
        if (((poligono[i].y > punto.y) != (poligono[j].y > punto.y)) &&
            (punto.x < (poligono[j].x - poligono[i].x) * (punto.y - poligono[i].y) /
            (poligono[j].y - poligono[i].y) + poligono[i].x)) {
            dentro = !dentro;
            }
    }
    return dentro;
}


void assignZeros(MREP *rep, uint pos, uint l, uint x1, uint x2, uint y1, uint y2, Point *Polygon, int sizePolygon)
{
    // void assignZeros(MREP * rep,uint pos,uint l,uint x1, uint x2, uint y1, uint y2, uint ** rect, uint r_size, Point * Polygon, int sizePolygon){
    for (int i = 0; i < K * K; i++)
    {
        uint dim = (x2 - x1) / K;
        uint y1t = y1 + (i / K) * dim;
        uint y2t = y1t + dim;
        uint x1t = x1 + dim * (i % K);
        uint x2t = x1t + dim;
        if (bitget(rep->btl->data, pos + i) == 0)
        {
            uint tpos = pos + i - rank1(rep->btl, pos + i);
            Point p;
            p.x = x1t;
            p.y = y1t;
            if (PointInsidePolygon(p, Polygon, sizePolygon))
                bitwrite(rep->tp, tpos, 1, 1);
        }
        else if (l < rep->maxLevel)
        {
            uint posR = rank1(rep->btl, pos + i) * K * K;
            assignZeros(rep, posR, l + 1, x1t, x2t, y1t, y2t, Polygon, sizePolygon);
        }
    }
}

/*void assignZeros(MREP * rep,uint pos,uint l,uint x1, uint x2, uint y1, uint y2, uint ** rect, uint r_size){
    for(int i=0;i<K*K;i++){
        uint dim = (x2-x1)/K;
        uint y1t = y1 + (i/K)*dim;
        uint y2t = y1t + dim;
        uint x1t = x1 + dim*(i%K);
        uint x2t = x1t + dim;
        if(bitget(rep->btl->data,pos+i)==0){
            uint tpos = pos+i-rank1(rep->btl,pos+i);
            for(int j=0;j<r_size;j++){
                if(x1t >= rect[j][0] && x1t <= rect[j][2] && y1t >= rect[j][1] && y1t <= rect[j][3]) bitwrite (rep->tp, tpos,1,1);
            }
        }
        else if(l < rep->maxLevel){
            uint posR = rank1(rep->btl,pos+i)*K*K;
            assignZeros(rep,posR,l+1,x1t, x2t, y1t, y2t, rect, r_size);
        }
    }
}*/

uint quadrantCount(MREP *rep, uint i)
{
    bool isALeafstart, isALeafend;
    int start, end;
    if (i == -1)
    {
        isALeafstart = false;
        isALeafend = false;
        start = 0;
        end = K * K - 1;
        if (isBitSet(rep->btl, 0) == 0)
        {
            start = select1(rep->btl, rank1(rep->btl, 0) + 1);
        }
        if (isBitSet(rep->btl, end) == 0)
        {
            end = select1(rep->btl, rank1(rep->btl, end));
        }
    }
    else
    {
        isALeafstart = i >= rep->bt_len;
        isALeafend = i >= rep->bt_len;
        start = i;
        end = i;
    }

    while (!isALeafstart && !isALeafend)
    {
        start = rank1(rep->btl, start) * K * K;
        if (isBitSet(rep->btl, start) == 0)
        {
            start = select1(rep->btl, rank1(rep->btl, start) + 1);
        }

        end = rank1(rep->btl, end) * K * K + K * K - 1;
        if (isBitSet(rep->btl, end) == 0)
        {
            end = select1(rep->btl, rank1(rep->btl, end));
        }

        isALeafstart = start >= rep->bt_len;
        isALeafend = end >= rep->bt_len;
    }
    start--;
    int total = rank1(rep->btl, end) - rank1(rep->btl, start);
    return total;
}

uint compactCount(MREP *rep, uint pos, uint xi, uint xf, uint yi, uint yf, uint x1, uint x2, uint y1, uint y2, uint l)
{
    uint sum = 0;
    for (int hijo = 0; hijo < K * K; hijo++)
    {
        if (bitget(rep->btl->data, pos + hijo) == 1)
        {
            if (l < rep->maxLevel)
            {
                uint dim = (x2 - x1) / K;
                uint y1t = y1 + (hijo / K) * dim;
                uint y2t = y1t + dim;
                uint x1t = x1 + dim * (hijo % K);
                uint x2t = x1t + dim;
                if (xf >= x1t && xi <= x2t && yf >= y1t && yi <= y2t)
                {
                    if (xi <= x1t && xf >= x2t && yi <= y1t && yf >= y2t)
                        sum += quadrantCount(rep, pos + hijo);
                    else
                    {
                        uint posR = rank1(rep->btl, pos + hijo) * K * K;
                        sum += compactCount(rep, posR, xi, xf, yi, yf, x1t, x2t, y1t, y2t, l + 1);
                    }
                }
            }
            else
            {
                uint dim = (x2 - x1) / K;
                uint y1t = y1 + (hijo / K) * dim;
                uint x1t = x1 + dim * (hijo % K);
                if (x1t >= xi && x1t <= xf && y1t >= yi && y1t <= yf)
                {
                    ;
                    sum++;
                }
            }
        }
    }
    return sum;
}

uint callerCompactCount(MREP *rep, uint xi, uint xf, uint yi, uint yf)
{
    return compactCount(rep, 0, xi, xf, yi, yf, 0, rep->numberOfNodes, 0, rep->numberOfNodes, 0);
}

void AddItem2(MREP *rep, int elem, int cantx, int canty)
{
    if (rep->iniq != -1)
    {
        rep->finq++;
        rep->element[rep->finq] = elem;
        rep->basex[rep->finq] = cantx;
        rep->basey[rep->finq] = canty;
    }
    else
    {
        rep->iniq = 0;
        rep->finq = 0;
        rep->element[rep->iniq] = elem;
        rep->basex[rep->iniq] = cantx;
        rep->basey[rep->iniq] = canty;
    }
}

void RemoveItem2(MREP *rep)
{
    rep->iniq++;
}

QUEUEOFFCONS *AddItemOFFCONS(QUEUEOFFCONS *listpointer, uint offsetL, uint offsetR)
{

    if (listpointer != NULL)
    {
        QUEUEOFFCONS *lp = (QUEUEOFFCONS *)malloc(sizeof(struct QUEUEOFFCONS));
        finalQUEUEOFFCONS->link = lp;
        lp->link = NULL;
        lp->offsetL = offsetL;
        lp->offsetR = offsetR;
        finalQUEUEOFFCONS = lp;
        return listpointer;
    }
    else
    {
        listpointer = (QUEUEOFFCONS *)malloc(sizeof(struct QUEUEOFFCONS));
        listpointer->link = NULL;
        listpointer->offsetL = offsetL;
        listpointer->offsetR = offsetR;

        finalQUEUEOFFCONS = listpointer;
        return listpointer;
    }
}

QUEUEOFFCONS *RemoveItemOFFCONS(QUEUEOFFCONS *listpointer)
{
    QUEUEOFFCONS *tempp;
    tempp = listpointer->link;
    free(listpointer);
    return tempp;
}

uint exp_pow(uint base, uint pow)
{
    uint i, result = 1;
    for (i = 0; i < pow; i++)
        result *= base;

    return result;
}

MREP *compactCreateKTree(uint *xedges, uint *yedges, uint numberOfNodes, ulong numberOfEdges, uint maxl)
{

    MREP *rep;
    rep = (MREP *)malloc(sizeof(struct matrixRep));
    rep->maxLevel = maxl;
    rep->numberOfNodes = numberOfNodes;
    rep->numberOfEdges = numberOfEdges;
    rep->div_level_table = 0;
    rep->info = 0;
    rep->info2[0] = 0;
    rep->info2[1] = 0;
    rep->element = 0;
    rep->basex = 0;
    rep->basey = 0;

    ulong nedges = numberOfEdges;

    uint sizebt = 0;

    uint i, k, j, z, queuecont, conttmp, div_level;

    uint offsetL = 0;
    uint offsetR = 0;

    uint postotal = 0;
    tedge *tedges = (tedge *)malloc(sizeof(tedge) * nedges);

    for (i = 0; i < nedges; i++)
    {
        tedges[i].xval = xedges[i];
        tedges[i].yval = yedges[i];
    }

    QUEUEOFFCONS *q = NULL;
    finalQUEUEOFFCONS = q;

    uint *counterK = (uint *)malloc(sizeof(uint) * (K * K));
    uint *boundariesK = (uint *)malloc(sizeof(uint) * (K * K + 1));
    uint *pointerK = (uint *)malloc(sizeof(uint) * (K * K));

    uint tempk, tempx, tempy;

    uint *bits;
    bitRankW32Int *BTL;

    uint *bits_BTL = (uint *)malloc(sizeof(uint) * ((nedges * maxl * K * K + W - 1) / W));
    for (i = 0; i < ((nedges * maxl * K * K + W - 1) / W); i++)
        bits_BTL[i] = 0;
    bits = bits_BTL;

    q = AddItemOFFCONS(q, 0, nedges);
    queuecont = 1;
    for (i = 0; i < maxl; i++)
    {
        conttmp = 0;
        div_level = exp_pow(K, maxl - i);
        for (k = 0; k < queuecont; k++)
        {
            sizebt += K * K;
            offsetL = q->offsetL;
            offsetR = q->offsetR;

            for (j = 0; j < K * K; j++)
            {
                counterK[j] = 0;
                pointerK[j] = 0;
            }

            for (j = offsetL; j < offsetR; j++)
            {
                tedges[j].kval = (tedges[j].xval / div_level) * K + tedges[j].yval / div_level;
                tedges[j].xval = tedges[j].xval % div_level;
                tedges[j].yval = tedges[j].yval % div_level;

                counterK[tedges[j].kval]++;
            }

            boundariesK[0] = offsetL;
            for (j = 0; j < K * K; j++)
            {
                boundariesK[j + 1] = boundariesK[j] + counterK[j];
                pointerK[j] = boundariesK[j];

                if (boundariesK[j + 1] != boundariesK[j])
                {
                    conttmp++;
                    q = AddItemOFFCONS(q, boundariesK[j], boundariesK[j + 1]);

                    bitset(bits, postotal);
                }
                postotal++;
            }

            for (z = 0; z < K * K; z++)
            {
                while (pointerK[z] < boundariesK[z + 1])
                {
                    if (tedges[pointerK[z]].kval != z)
                    {
                        tempk = tedges[pointerK[z]].kval;
                        tempx = tedges[pointerK[z]].xval;
                        tempy = tedges[pointerK[z]].yval;

                        while (tedges[pointerK[tempk]].kval == tempk)
                        {
                            pointerK[tempk]++;
                        }

                        tedges[pointerK[z]].kval = tedges[pointerK[tempk]].kval;
                        tedges[pointerK[z]].xval = tedges[pointerK[tempk]].xval;
                        tedges[pointerK[z]].yval = tedges[pointerK[tempk]].yval;

                        tedges[pointerK[tempk]].kval = tempk;
                        tedges[pointerK[tempk]].xval = tempx;
                        tedges[pointerK[tempk]].yval = tempy;
                        pointerK[tempk]++;
                    }
                    else
                        pointerK[z]++;
                }
            }
            std::sort(tedges + offsetL, tedges + offsetR, [](const tedge& a, const tedge& b) {
                return a.kval < b.kval;
            });         

            for (z = offsetL; z < offsetR - 1; z++)
                if (tedges[z].kval > tedges[z + 1].kval)
                {
                    fprintf(stderr, "error compactCreateKTree : %d\n", z);
                    fprintf(stderr, "kval[%d] = %u, kval[%d] = %u\n", z, tedges[z].kval, z+1, tedges[z+1].kval);
                    fprintf(stderr, "xval[%d] = %u, yval[%d] = %u\n", z, tedges[z].xval, z, tedges[z].yval);
                    fprintf(stderr, "xval[%d] = %u, yval[%d] = %u\n", z+1, tedges[z+1].xval, z+1, tedges[z+1].yval);
                    exit(-1);
                }
            q = (QUEUEOFFCONS *)RemoveItemOFFCONS(q);
        }
        queuecont = conttmp;
    }

    rep->bt_len = postotal;

    uint counttotal = 0;
    while (q != NULL)
    {

        offsetL = q->offsetL;
        offsetR = q->offsetR;

        for (j = 0; j < K * K; j++)
        {
            counterK[j] = 0;
        }

        div_level = K;
        for (j = offsetL; j < offsetR; j++)
        {
            tedges[j].xval = tedges[j].xval % K;
            tedges[j].yval = tedges[j].yval % K;
            tedges[j].kval = tedges[j].xval * K + tedges[j].yval;
            counterK[tedges[j].kval]++;
        }

        for (j = 0; j < K * K; j++)
        {

            if (counterK[j] > 0)
            {
                conttmp++;
                counttotal++;
                bitset(bits_BTL, postotal);
            }
            postotal++;

            if (counterK[j] > 1)
            {
                fprintf(stderr, "error compactCreateKTree 2\n");
                exit(-1);
            }
        }
        q = (QUEUEOFFCONS *)RemoveItemOFFCONS(q);
    }

    free(counterK);
    free(boundariesK);
    free(pointerK);
    free(tedges);

    BTL = createBitRankW32Int(bits_BTL, postotal, 1, 20);

    rep->btl = BTL;
    rep->btl_len = postotal;

    return rep;
}
static uint wordsForBits(uint bits) {
    return bits / W + 1;
}

void saveRepresentation(MREP *rep, char *basename)
{
    if (rep == NULL) {
        printf("Error! La estructura a guardar no existe\n");
        return;
    }

    if (rep->btl == NULL || rep->btl->data == NULL || rep->btl->Rs == NULL || rep->tp == NULL) {
        printf("Error! La estructura interna está incompleta\n");
        return;
    }

    size_t filename_len = strlen(basename) + strlen(".kt") + 1;
    char *filename = (char *)malloc(filename_len);

    if (filename == NULL) {
        printf("Error! No se pudo reservar memoria para filename\n");
        return;
    }

    strcpy(filename, basename);
    strcat(filename, ".kt");

    FILE *ft = fopen(filename, "wb");

    if (ft == NULL) {
        printf("Error! No se pudo abrir el archivo para escritura: %s\n", filename);
        free(filename);
        return;
    }

    uint n  = rep->btl_len;
    uint s  = rep->btl->s;
    uint nWordsBtl = wordsForBits(rep->btl_len);
    uint nRs       = n / s + 1;
    uint nWordsTp  = wordsForBits(rep->bp_len);

    fwrite(&(rep->numberOfNodes), sizeof(uint), 1, ft);
    fwrite(&(rep->numberOfEdges), sizeof(ulong), 1, ft);
    fwrite(&(rep->maxLevel), sizeof(uint), 1, ft);

    fwrite(&(rep->btl_len), sizeof(uint), 1, ft);
    fwrite(&(rep->bt_len), sizeof(uint), 1, ft);
    fwrite(&(rep->bp_len), sizeof(uint), 1, ft);

    fwrite(&(rep->btl->factor), sizeof(uint), 1, ft);

    fwrite(rep->btl->data, sizeof(uint), nWordsBtl, ft);
    fwrite(rep->btl->Rs, sizeof(uint), nRs, ft);
    fwrite(rep->tp, sizeof(uint), nWordsTp, ft);

    fclose(ft);
    free(filename);
}

/*
void saveRepresentation(MREP *rep, char *basename)
{
    if (rep == NULL)
    {
        printf("Error! La estructura a guardar no existe\n");
        return;
    }

    char *filename = (char *)malloc(sizeof(char) * (strlen(basename) + 4));
    strcpy(filename, basename);
    strcat(filename, ".kt");
    FILE *ft = fopen(filename, "w");
    fwrite(&(rep->numberOfNodes), sizeof(uint), 1, ft);
    fwrite(&(rep->numberOfEdges), sizeof(ulong), 1, ft);
    fwrite(&(rep->maxLevel), sizeof(uint), 1, ft);
    uint s, n, n2;
    s = rep->btl->s;
    n = rep->btl_len;
    n2 = rep->btl_len;
    fwrite(&(rep->btl_len), sizeof(uint), 1, ft);
    fwrite(&(rep->bt_len), sizeof(uint), 1, ft);
    fwrite(&(rep->bp_len), sizeof(uint), 1, ft); // del bitmap T'
    fwrite(&(rep->btl->factor), sizeof(uint), 1, ft);
    fwrite(rep->btl->data, sizeof(uint), n2 / W + 1, ft);
    fwrite(rep->btl->Rs, sizeof(uint), n / s + 1, ft);
    fwrite(rep->tp, sizeof(uint), rep->bp_len / W + 1, ft); // T'

    fclose(ft);
    free(filename);
}*/
MREP *loadRepresentation(char *basename)
{
    size_t filename_len = strlen(basename) + strlen(".kt") + 1;
    char *filename = (char *)malloc(filename_len);

    if (filename == NULL) {
        printf("Error! No se pudo reservar memoria para filename\n");
        return NULL;
    }

    strcpy(filename, basename);
    strcat(filename, ".kt");

    FILE *ft = fopen(filename, "rb");

    if (ft == NULL) {
        printf("Error! No se pudo abrir el archivo para lectura: %s\n", filename);
        free(filename);
        return NULL;
    }

    MREP *rep = (MREP *)malloc(sizeof(struct matrixRep));

    if (rep == NULL) {
        printf("Error! No se pudo reservar memoria para MREP\n");
        fclose(ft);
        free(filename);
        return NULL;
    }

    rep->btl = (bitRankW32Int *)malloc(sizeof(struct sbitRankW32Int));

    if (rep->btl == NULL) {
        printf("Error! No se pudo reservar memoria para btl\n");
        free(rep);
        fclose(ft);
        free(filename);
        return NULL;
    }

    fread(&(rep->numberOfNodes), sizeof(uint), 1, ft);
    fread(&(rep->numberOfEdges), sizeof(ulong), 1, ft);
    fread(&(rep->maxLevel), sizeof(uint), 1, ft);

    fread(&(rep->btl_len), sizeof(uint), 1, ft);
    fread(&(rep->bt_len), sizeof(uint), 1, ft);
    fread(&(rep->bp_len), sizeof(uint), 1, ft);

    rep->btl->b = 32;

    fread(&(rep->btl->factor), sizeof(uint), 1, ft);

    rep->btl->s = rep->btl->b * rep->btl->factor;
    rep->btl->n = rep->btl_len;
    rep->btl->integers = rep->btl_len / W;
    rep->btl->owner = 1;

    uint nWordsBtl = wordsForBits(rep->btl_len);
    uint nRs       = rep->btl_len / rep->btl->s + 1;
    uint nWordsTp  = wordsForBits(rep->bp_len);

    rep->btl->data = (uint *)malloc(sizeof(uint) * nWordsBtl);
    rep->btl->Rs   = (uint *)malloc(sizeof(uint) * nRs);
    rep->tp        = (uint *)malloc(sizeof(uint) * nWordsTp);

    if (rep->btl->data == NULL || rep->btl->Rs == NULL || rep->tp == NULL) {
        printf("Error! No se pudo reservar memoria para bitmaps\n");

        free(rep->btl->data);
        free(rep->btl->Rs);
        free(rep->tp);
        free(rep->btl);
        free(rep);

        fclose(ft);
        free(filename);
        return NULL;
    }

    fread(rep->btl->data, sizeof(uint), nWordsBtl, ft);
    fread(rep->btl->Rs, sizeof(uint), nRs, ft);
    fread(rep->tp, sizeof(uint), nWordsTp, ft);

    rep->info = (uint *)malloc(sizeof(uint) * MAX_INFO);
    rep->element = (uint *)malloc(sizeof(uint) * MAX_INFO);
    rep->basex = (uint *)malloc(sizeof(uint) * MAX_INFO);
    rep->basey = (uint *)malloc(sizeof(uint) * MAX_INFO);

    rep->iniq = -1;
    rep->finq = -1;

    rep->info2[0] = (uint *)malloc(sizeof(uint) * MAX_INFO);
    rep->info2[1] = (uint *)malloc(sizeof(uint) * MAX_INFO);

    rep->div_level_table = (uint *)malloc(sizeof(uint) * (rep->maxLevel + 1));

    for (int i = 0; i <= rep->maxLevel; i++) {
        rep->div_level_table[i] = exp_pow(K, rep->maxLevel - i);
    }

    fclose(ft);
    free(filename);

    return rep;
}
/*
MREP *loadRepresentation(char *basename)
{
    MREP *rep;
    int i;
    rep = (MREP *)malloc(sizeof(struct matrixRep));
    rep->btl = (bitRankW32Int *)malloc(sizeof(struct sbitRankW32Int));
    char *filename = (char *)malloc(sizeof(char) * (strlen(basename) + 4));
    strcpy(filename, basename);
    strcat(filename, ".kt");
    FILE *ft = fopen(filename, "r");
    fread(&(rep->numberOfNodes), sizeof(uint), 1, ft);
    fread(&(rep->numberOfEdges), sizeof(ulong), 1, ft);
    fread(&(rep->maxLevel), sizeof(uint), 1, ft);
    
    fread(&(rep->btl_len), sizeof(uint), 1, ft);
    fread(&(rep->bt_len), sizeof(uint), 1, ft);
    fread(&(rep->bp_len), sizeof(uint), 1, ft); // ← Leemos bp_len


    rep->btl->b = 32;
    uint b = rep->btl->b;
    fread(&(rep->btl->factor), sizeof(uint), 1, ft);
    rep->btl->s = b * rep->btl->factor;
    uint s = rep->btl->s;
    rep->btl->n = rep->btl_len;
    uint n = rep->btl->n;
    uint n2 = rep->btl_len;
    rep->btl->integers = n / W;
    rep->btl->data = (uint *)malloc(sizeof(uint) * (n2 / W + 1));

    fread(rep->btl->data, sizeof(uint), n2 / W + 1, ft);
    rep->btl->owner = 1;
    rep->btl->Rs = (uint *)malloc(sizeof(uint) * (n / s + 1));
    fread(rep->btl->Rs, sizeof(uint), n / s + 1, ft);

    // Leemos el bitmap T' (tp)
    rep->tp = (uint *)malloc(sizeof(uint) * (rep->bp_len / W + 1));
    fread(rep->tp, sizeof(uint), rep->bp_len / W + 1, ft);


    rep->info = (uint *)malloc(sizeof(uint) * MAX_INFO);
    rep->element = (uint *)malloc(sizeof(uint) * MAX_INFO);
    rep->basex = (uint *)malloc(sizeof(uint) * MAX_INFO);
    rep->basey = (uint *)malloc(sizeof(uint) * MAX_INFO);
    rep->iniq = -1;
    rep->finq = -1;

    rep->info2[0] = (uint *)malloc(sizeof(uint) * MAX_INFO);
    rep->info2[1] = (uint *)malloc(sizeof(uint) * MAX_INFO);

    rep->div_level_table = (uint *)malloc(sizeof(uint) * (rep->maxLevel + 1));
    for (i = 0; i <= rep->maxLevel; i++)
        rep->div_level_table[i] = exp_pow(K, rep->maxLevel - i);
    
    fclose(ft);
    free(filename);
    return rep;
}*/

void destroyRepresentation(MREP *rep)
{
    if (rep == NULL)
        return;

    if (rep->btl != NULL)
        destroyBitRankW32Int(rep->btl);

    free(rep->info);
    free(rep->info2[0]);
    free(rep->info2[1]);
    free(rep->element);
    free(rep->basex);
    free(rep->basey);
    free(rep->div_level_table);
    free(rep->tp);

    free(rep);
}

void recursiveDecompression(MREP *rep, uint *tmp_in, uint *tmp_out, ulong *tmp_p, ulong *sizein, ulong *pointerL, uint dp, uint dq, uint x, int l);

void recursiveDecompression(MREP *rep, uint *tmp_in, uint *tmp_out, ulong *tmp_p, ulong *sizein, ulong *pointerL, uint dp, uint dq, uint x, int l)
{
    int i, j;
    uint y, divlevel;
    if (l == rep->maxLevel)
    {
        if (bitget(rep->btl->data, x))
        {
            tmp_in[*tmp_p] = dp;
            tmp_out[*tmp_p] = dq;
            sizein[dp]++;
            (*tmp_p)++;
        }
    }

    if (((l == rep->maxLevel - 1) && (bitget(rep->btl->data, x))))
    {
        // y=rank(rep->btl,x)*K*K;
        y = pointerL[l + 1];
        pointerL[l + 1] += K * K;
        for (i = 0; i < K; i++)
        {
            for (j = 0; j < K; j++)
            {
                recursiveDecompression(rep, tmp_in, tmp_out, tmp_p, sizein, pointerL, dp + i, dq + j, y + K * i + j,
                                       l + 1);
            }
        }
    }

    if ((x == -1) || ((l < rep->maxLevel - 1) && (bitget(rep->btl->data, x))))
    {
        y = pointerL[l + 1];
        pointerL[l + 1] += K * K;

        divlevel = rep->div_level_table[l + 1];
        for (i = 0; i < K; i++)
        {
            for (j = 0; j < K; j++)
            {
                recursiveDecompression(rep, tmp_in, tmp_out, tmp_p, sizein, pointerL, dp + divlevel * i,
                                       dq + divlevel * j, y + K * i + j, l + 1);
            }
        }
    }
}

int *compactFullDecompression(MREP *rep)
{
    ulong p = 0;
    uint *in = (uint *)malloc(sizeof(uint) * rep->numberOfEdges);
    uint *out = (uint *)malloc(sizeof(uint) * rep->numberOfEdges);
    ulong *sizein = (ulong *)malloc(sizeof(ulong) * (rep->numberOfNodes + 1));
    int i;
    for (i = 0; i < rep->numberOfNodes; i++)
        sizein[i] = 0;

    ulong *pointerL = (ulong *)malloc(sizeof(ulong) * (rep->numberOfNodes + 1));

    pointerL[0] = 0;
    pointerL[1] = K * K;
    for (i = 2; i <= rep->maxLevel; i++)
    {
        pointerL[i] = (rank1(rep->btl, pointerL[i - 1] - 1) + 1) * K * K;
    }

    recursiveDecompression(rep, in, out, &p, sizein, pointerL, 0, 0, -1, -1);

    int *lista = (int *)malloc(sizeof(int) * (rep->numberOfEdges + rep->numberOfNodes));

    ulong suma = 0;
    ulong tmp = 0;
    for (i = 0; i < rep->numberOfNodes; i++)
    {
        tmp = sizein[i];
        lista[suma] = -(i + 1);
        sizein[i] = suma + 1;
        suma = suma + tmp + 1;
    }

    sizein[rep->numberOfNodes] = suma;

    for (i = 0; i < rep->numberOfEdges; i++)
    {
        lista[sizein[in[i]]] = out[i] + 1;
        sizein[in[i]]++;
    }

    return lista;
}
