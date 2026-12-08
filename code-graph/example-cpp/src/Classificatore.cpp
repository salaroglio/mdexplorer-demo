#include "Classificatore.h"
#include "Utilita.h"

namespace alpina {

void Classificatore::Aggiungi(const RegolaPriorita* regola) {
    if (quante_ == MaxRegole) {
        REGISTRA("troppe regole: ignorata");
        return;
    }
    REGISTRA(regola->Nome());
    regole_[quante_++] = regola;
}

int Classificatore::Calcola(const Ticket& ticket) const {
    int totale = 0;
    for (int i = 0; i < quante_; i++) {
        totale += regole_[i]->Punteggio(ticket);
    }
    return Limita(totale, 0, 100);
}

} // namespace alpina
