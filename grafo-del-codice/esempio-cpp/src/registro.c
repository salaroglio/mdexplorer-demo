/* Il registro delle operazioni, in C. */
#include "registro.h"

/* Dichiarata qui per non dipendere dalle intestazioni del compilatore. */
int printf(const char* formato, ...);

static int righe_scritte = 0;

void registro_scrivi(const char* file, const char* messaggio)
{
    printf("[%s] %s\n", file, messaggio);
    righe_scritte++;
}

void registro_numero(const char* file, const char* etichetta, int valore)
{
    printf("[%s] %s: %d\n", file, etichetta, valore);
    righe_scritte++;
}

int registro_righe(void)
{
    return righe_scritte;
}
