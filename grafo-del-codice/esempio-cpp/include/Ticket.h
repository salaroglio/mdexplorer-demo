// Un ticket dell'help desk, come lo vede il motore delle priorità.
#pragma once

namespace alpina {

struct Ticket {
    int id = 0;
    const char* categoria = "";  // per esempio "accesso", "rete", "fatturazione"
    int minutiAperto = 0;        // da quanto aspetta una risposta
    bool clienteVip = false;
    int operatoreId = 0;
};

} // namespace alpina
