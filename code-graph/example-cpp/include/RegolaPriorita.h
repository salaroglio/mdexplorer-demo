// Una regola che dà punti di priorità a un ticket. Le regole concrete stanno in RegoleBase.cpp.
#pragma once

#include "Ticket.h"

namespace alpina {

class RegolaPriorita {
public:
    virtual ~RegolaPriorita() = default;
    // Quanti punti di priorità vale il ticket per questa regola.
    virtual int Punteggio(const Ticket& ticket) const = 0;
    virtual const char* Nome() const = 0;
};

// Più il ticket aspetta, più sale: un punto ogni quindici minuti.
class RegolaAttesa : public RegolaPriorita {
public:
    int Punteggio(const Ticket& ticket) const override;
    const char* Nome() const override { return "attesa"; }
};

// Il cliente con il contratto VIP passa avanti.
class RegolaVip : public RegolaPriorita {
public:
    explicit RegolaVip(int bonus) : bonus_(bonus) {}
    int Punteggio(const Ticket& ticket) const override;
    const char* Nome() const override { return "vip"; }
private:
    int bonus_;
};

} // namespace alpina
