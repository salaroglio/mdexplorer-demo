#include "ArchivioTicket.h"

namespace alpina {

const char* ArchivioTicket::SegnaUrgente(const Ticket& ticket) const {
    (void)ticket;  // l'ID va nel parametro :id quando si esegue
    return "UPDATE TICKET SET STATO = 'URGENTE' WHERE ID = :id";
}

const char* ArchivioTicket::ContaAperti(int operatoreId) const {
    (void)operatoreId;
    return "SELECT COUNT(*) FROM TICKET WHERE STATO = 'APERTO' AND OPERATORE_ID = :operatore";
}

} // namespace alpina
