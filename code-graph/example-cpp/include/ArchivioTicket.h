// Le query sul database dei ticket. Sono stringhe SQL: MdExplorer le legge e collega le tabelle.
#pragma once

#include "Ticket.h"

namespace alpina {

class ArchivioTicket {
public:
    // L'aggiornamento che segna urgente un ticket.
    const char* SegnaUrgente(const Ticket& ticket) const;
    // La query che conta i ticket aperti di un operatore.
    const char* ContaAperti(int operatoreId) const;
};

} // namespace alpina
