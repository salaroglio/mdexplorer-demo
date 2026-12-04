/* Il registro delle operazioni, scritto in C: lo usa anche il codice C++. */
#ifndef ALPINA_REGISTRO_H
#define ALPINA_REGISTRO_H

#ifdef __cplusplus
extern "C" {
#endif

/* Scrive una riga: il file che la scrive e il messaggio. */
void registro_scrivi(const char* file, const char* messaggio);

/* Scrive una riga con un numero: il file, che cosa è, il valore. */
void registro_numero(const char* file, const char* etichetta, int valore);

/* Quante righe sono state scritte finora. */
int registro_righe(void);

#ifdef __cplusplus
}
#endif

#endif
