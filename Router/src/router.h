#include <systemc>
#include <tlm>
#include <tlm_utils/simple_initiator_socket.h>
#include <tlm_utils/simple_target_socket.h>

#include <array>
#include <cstdint>
#include <iomanip>
#include <iostream>

using namespace std;
using namespace sc_core;
using namespace tlm;
using namespace tlm_utils;

template<unsigned int N_TARGETS>
struct Router : public sc_module{

    simple_target_socket<Router> target_socket;
    simple_initiator_socket_tagged<Router>* initiator_socket[N_TARGETS];

    explicit Router(sc_module_name name)
    : sc_module(name),
      target_socket("target_socket")
    {
        target_socket.register_b_transport(this,&Router::b_transport);

        for(unsigned int i=0;i<N_TARGETS;i++)
        {
            char txt[20];
            sprintf(txt, "socket_%d", i);
            initiator_socket[i] = new simple_initiator_socket_tagged<Router>(txt);
        }
    }

    virtual void b_transport(tlm_generic_payload& trans, sc_time& delay)
    {
        sc_dt::uint64 address = trans.get_address();
        sc_dt::uint64 masked_address;
        unsigned int target_nr = decode_address( address, masked_address);

        trans.set_address( masked_address );

        ( *initiator_socket[target_nr] )->b_transport( trans, delay );

    }

    inline unsigned int decode_address( sc_dt::uint64 address, sc_dt::uint64& masked_address )
    {
        unsigned int target_nr = static_cast<unsigned int>( (address >> 8) & 0x3 );
        masked_address = address & 0xFF;

        cout << sc_time_stamp()
         << " [ROUTER-DECODE]"
         << " Global Address = 0x" << hex << address
         << " Target Number = " << dec << target_nr
         << " Local Address = 0x" << hex << masked_address
         << "\n";

        return target_nr;
    }

    inline sc_dt::uint64 compose_address( unsigned int target_nr, sc_dt::uint64 address)
    {
        return (target_nr << 8) | (address & 0xFF);
    }
};