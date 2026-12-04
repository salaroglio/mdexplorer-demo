#include "RegolaPriorita.h"
#include "Utilita.h"

namespace alpina {

int RegolaAttesa::Punteggio(const Ticket& ticket) const {
    return Limita(ticket.minutiAperto / 15, 0, 40);
}

int RegolaVip::Punteggio(const Ticket& ticket) const {
    return ticket.clienteVip ? bonus_ : 0;
}

} // namespace alpina
