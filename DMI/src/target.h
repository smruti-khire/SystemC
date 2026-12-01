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

struct Target : sc_module{

    simple_target_socket<Target> socket;
    int target_mem[256] = {};

    SC_CTOR(Target)
        : socket("socket")
    {
        socket.register_b_transport(this, &Target::b_transport);
        socket.register_get_direct_mem_ptr(this, &Target::get_direct_mem_ptr);

        SC_THREAD(run);
    }
    
    void b_transport(tlm_generic_payload& trans, sc_time& delay)
    {

        tlm::tlm_command cmd = trans.get_command();
        sc_dt::uint64    adr = trans.get_address() / 4;
        unsigned char*   ptr = trans.get_data_ptr();
        unsigned int     len = trans.get_data_length();
    
        if ( cmd == tlm::TLM_READ_COMMAND )
        {
            memcpy(ptr, &target_mem[adr], len);
            cout<< sc_time_stamp()
                  << " [TARGET] b_transport TLM_READ_COMMAND"<< '\n';
        }
        
        else if ( cmd == tlm::TLM_WRITE_COMMAND )
        {
            memcpy(&target_mem[adr], ptr, len);
            cout<< sc_time_stamp()
                  << " [TARGET] b_transport TLM_WRITE_COMMAND"<< '\n';
        }
        

        trans.set_dmi_allowed(true);

        wait(delay);

        trans.set_response_status( tlm::TLM_OK_RESPONSE );
    }

    virtual bool get_direct_mem_ptr(tlm_generic_payload& trans,tlm_dmi& dmi_data)
    {
        dmi_data.allow_read_write();
        dmi_data.set_dmi_ptr( reinterpret_cast<unsigned char*>( &target_mem[0] ) );
        dmi_data.set_start_address( 0 );
        dmi_data.set_end_address(sizeof(target_mem)-1);
        dmi_data.set_read_latency(sc_time(10,SC_NS));
        dmi_data.set_write_latency(sc_time(10,SC_NS));

        cout << sc_time_stamp() << " [TARGET] DMI granted\n";

        return true;
    }

    void run()
    {
        wait(45, SC_NS);
        socket->invalidate_direct_mem_ptr(0,sizeof(target_mem)-1);
    }
};