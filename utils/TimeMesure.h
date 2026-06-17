#ifndef TIMEMESURE_H_
#define TIMEMESURE_H_

#include <sys/resource.h>
#include <sys/time.h>
#include <stdlib.h>
#include <iostream>

typedef struct scronometer {
    double utime0, stime0, wtime0, utime1, stime1, wtime1;
} Cronometer;

void uswtime(double *usertime, double *systime, double *walltime) {
    struct rusage buffer;
    struct timeval tp;
    struct timezone tzp;

    getrusage(RUSAGE_SELF, &buffer);
    gettimeofday(&tp, &tzp);
    *usertime = (double) buffer.ru_utime.tv_sec + 1.0e-6 * buffer.ru_utime.tv_usec;
    *systime = (double) buffer.ru_stime.tv_sec + 1.0e-6 * buffer.ru_stime.tv_usec;
    *walltime = (double) tp.tv_sec + 1.0e-6 * tp.tv_usec;
}

Cronometer* cCronometer() {
    Cronometer* c = (Cronometer*)malloc(sizeof(Cronometer));
    c->utime0 = 0; c->utime1 = 0;
    c->stime0 = 0; c->stime1 = 0;
    c->wtime0 = 0; c->wtime1 = 0;
    return c;
}

// Inicia o reinicia el cronómetro cronom
void start_clock(Cronometer* cronom) {
    uswtime(&cronom->utime0, &cronom->stime0, &cronom->wtime0);
}

// Detiene el cronómetro y devuelve el tiempo de CPU (user+system) en segundos
// Si el cronómetro no se ha iniciado retorna un valor negativo.
double stop_clock(Cronometer* cronom) {
    uswtime(&cronom->utime1, &cronom->stime1, &cronom->wtime1);
    return (cronom->utime1 - cronom->utime0 + cronom->stime1 - cronom->stime0);
}

// Entrega los tiempos si el cronómetro está detenido, de otro modo entrega -1
double userTime(Cronometer* cronom) {
    return (cronom->utime1 != 0) ? cronom->utime1 - cronom->utime0 : -1;
}

double sysTime(Cronometer* cronom) {
    return (cronom->stime1 != 0) ? cronom->stime1 - cronom->stime0 : -1;
}

double wallTime(Cronometer* cronom) {
    return (cronom->wtime1 != 0) ? cronom->wtime1 - cronom->wtime0 : -1;
}

#endif /* TIMEMESURE_H_ */
