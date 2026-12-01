#include "initiator.h"
#include "target.h"

int sc_main(int, char*[])
{
    Initiator initiator("initiator");
    Target target("target");

    initiator.socket.bind(target.socket);

    sc_start();
    return 0;
}