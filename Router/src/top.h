#include "initiator.h"
#include "target.h"
#include "router.h"

struct Top : public sc_module{

    Initiator* initiator;
    Router<4>* router;
    Memory* memory[4];


    SC_CTOR(Top)
    {
        initiator = new Initiator("initiator");
        router = new Router<4>("router");

        initiator->socket.bind(router->target_socket);
        
        for(int i=0;i<4;i++)
        {
            char txt[20];
            sprintf(txt,"memory_%d",i);
            memory[i] = new Memory(txt);

            router->initiator_socket[i]->bind(memory[i]->socket);
        }

    }

};