// Mette insieme le regole e calcola la priorità di un ticket.
#pragma once

#include "RegolaPriorita.h"

namespace alpina {

class Classificatore {
public:
    // Aggiunge una regola; oltre MaxRegole la ignora e lo scrive nel registro.
    void Aggiungi(const RegolaPriorita* regola);
    // La priorità del ticket, da 0 a 100: la somma dei punti di tutte le regole.
    int Calcola(const Ticket& ticket) const;
    // Sopra questa soglia il ticket va al secondo livello.
    static constexpr int SogliaUrgente = 60;
    static constexpr int MaxRegole = 8;
private:
    const RegolaPriorita* regole_[MaxRegole] = {};
    int quante_ = 0;
};

} // namespace alpina
