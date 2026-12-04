// Il motore delle priorità dei ticket: un piccolo programma da riga di comando.
#include "ArchivioTicket.h"
#include "Classificatore.h"
#include "Utilita.h"

using namespace alpina;

int main() {
    RegolaAttesa attesa;
    RegolaVip vip(30);

    Classificatore classificatore;
    classificatore.Aggiungi(&attesa);
    classificatore.Aggiungi(&vip);

    Ticket ticket;
    ticket.id = 4211;
    ticket.categoria = "accesso";
    ticket.minutiAperto = 480;
    ticket.clienteVip = true;
    ticket.operatoreId = 7;

    const int priorita = classificatore.Calcola(ticket);
    registro_numero(__FILE__, "priorità del ticket 4211", priorita);

    if (priorita >= Classificatore::SogliaUrgente) {
        ArchivioTicket archivio;
        REGISTRA(archivio.SegnaUrgente(ticket));
    }
    return 0;
}
