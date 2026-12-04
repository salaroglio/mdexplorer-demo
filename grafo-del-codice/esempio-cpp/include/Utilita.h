// Piccole utilità comuni: un template e la macro del registro.
#pragma once

#include "registro.h"

namespace alpina {

// Tiene un valore fra un minimo e un massimo.
template <typename T>
T Limita(T valore, T minimo, T massimo) {
    if (valore < minimo) return minimo;
    if (valore > massimo) return massimo;
    return valore;
}

} // namespace alpina

// Scrive una riga nel registro con il nome del file che la scrive. La chiamata dentro la macro
// finisce nel grafo alla riga dove la macro è usata. HELPDESK_REGISTRO la definisce il progetto.
#ifdef HELPDESK_REGISTRO
#define REGISTRA(messaggio) registro_scrivi(__FILE__, (messaggio))
#else
#define REGISTRA(messaggio) ((void)0)
#endif
