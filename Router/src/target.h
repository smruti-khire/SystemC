#include <systemc>
#include <tlm>
#include <tlm_utils/simple_target_socket.h>

#include <array>
#include <cstdint>
#include <iomanip>
#include <iostream>

using namespace std;
using namespace sc_core;
using namespace tlm;
using namespace tlm_utils;

struct Memory : sc_module{

    simple_target_socket<Memory> socket;
    int target_mem[256] = {};
    
    static unsigned int mem_nr;

    SC_CTOR(Memory)
        : socket("socket")
    {
        socket.register_b_transport(this, &Memory::b_transport);
        ++mem_nr;
    }
    
    virtual void b_transport(tlm_generic_payload& trans, sc_time& delay)
    {
        tlm::tlm_command cmd = trans.get_command();
        sc_dt::uint64    adr = trans.get_address() / 4;
        unsigned char*   ptr = trans.get_data_ptr();
        unsigned int     len = trans.get_data_length();
        unsigned char*   byt = trans.get_byte_enable_ptr();
        unsigned int     wid = trans.get_streaming_width();

        cout << sc_time_stamp() << " [MEMORY: " << name() << "] Transaction received\n";

        
        if (adr >= 256) {
        trans.set_response_status( tlm::TLM_ADDRESS_ERROR_RESPONSE );
        return;
        }
        if (byt != 0) {
        trans.set_response_status( tlm::TLM_BYTE_ENABLE_ERROR_RESPONSE );
        return;
        }
        if (len > 4 || wid < len) {
        trans.set_response_status( tlm::TLM_BURST_ERROR_RESPONSE );
        return;
        }

        wait(delay);
        delay = SC_ZERO_TIME;

        
        if ( cmd == tlm::TLM_READ_COMMAND )
        memcpy(ptr, &target_mem[adr], len);
        else if ( cmd == tlm::TLM_WRITE_COMMAND )
        memcpy(&target_mem[adr], ptr, len);

        trans.set_response_status( tlm::TLM_OK_RESPONSE );

         cout << sc_time_stamp()
         << " [MEMORY: " << name()
         << "] Returning response to Router"
         << " Status = OK\n";
 
    }

};

unsigned int Memory::mem_nr = 0;