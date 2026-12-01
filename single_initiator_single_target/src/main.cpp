/*
 This model implements a single initiator and single target using 
 blocking transport (b_transport). The initiator performs a WRITE 
 transaction in the target's memory, followed by a READ transaction 
 to verify the stored data. 
 The model demonstrates transaction communication through TLM sockets, 
 memory access, data transfer, response status handling between transactions.
 */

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

struct Initiator : public sc_core::sc_module
{
    simple_initiator_socket<Initiator> socket;
    int write_data = 5;
    int read_data = 0;

    SC_CTOR(Initiator)
        : socket("socket")
    {
        SC_THREAD(run);
    }

    void run()
    {
        tlm_generic_payload trans;
        sc_time delay = SC_ZERO_TIME;
        
        trans.set_command(tlm::TLM_WRITE_COMMAND);
        trans.set_address(0x10);
        trans.set_data_ptr(reinterpret_cast<unsigned char*>(&write_data));
        trans.set_data_length(4);
        trans.set_streaming_width( 4 ); 
        trans.set_byte_enable_ptr(nullptr);
        trans.set_dmi_allowed(false);
        trans.set_response_status(tlm::TLM_INCOMPLETE_RESPONSE);

        cout<< sc_time_stamp()
                  << " [INITIATOR] issuing TLM_WRITE_COMMAND"<< '\n';

        
        socket->b_transport(trans, delay);

        if( trans.is_response_error() )
        SC_REPORT_ERROR("TLM-2", "Response error from b_transport");

        wait(10,SC_NS);

        trans.set_command(tlm::TLM_READ_COMMAND);
        trans.set_address(0x10);
        trans.set_data_ptr(reinterpret_cast<unsigned char*>(&read_data));
        trans.set_data_length(4);
        trans.set_streaming_width( 4 ); 
        trans.set_byte_enable_ptr(nullptr);
        trans.set_dmi_allowed(false);
        trans.set_response_status(tlm::TLM_INCOMPLETE_RESPONSE);

        cout << sc_time_stamp()
                  << " [INITIATOR] issuing TLM_READ_COMMAND"<< '\n';

        socket->b_transport(trans, delay);

        if( trans.is_response_error() )
        SC_REPORT_ERROR("TLM-2", "Response error from b_transport");

        cout << sc_time_stamp()
          << " [INITIATOR] Read data = " << read_data <<"\n";
    }
};

struct Target : sc_module{

    simple_target_socket<Target> socket;
    int target_mem[256] = {};

    SC_CTOR(Target)
        : socket("socket")
    {
        socket.register_b_transport(this, &Target::b_transport);
    }

    void b_transport(tlm_generic_payload& trans, sc_time& delay)
    {
        uint64_t addr = trans.get_address();
        auto* data = trans.get_data_ptr();
        int len = trans.get_data_length();

        uint64_t index = addr / sizeof(int);

        if(trans.get_command() == TLM_WRITE_COMMAND)
        {
            memcpy(&target_mem[index], data, len);

            cout<< sc_time_stamp()
                << " [TARGET] "
                << " address=0x" << std::hex << trans.get_address()
                << " data = "<< target_mem[index] <<"\n";
        }
        else if(trans.get_command() == TLM_READ_COMMAND)
        {
            memcpy(data, &target_mem[index], sizeof(int));
        }
        else
        {
            trans.set_response_status(TLM_COMMAND_ERROR_RESPONSE);
            return;
        }
        wait(5,SC_NS);

        trans.set_response_status(TLM_OK_RESPONSE);
    }

};

int sc_main(int, char*[])
{
    Initiator initiator("initiator");
    Target target("target");

    initiator.socket.bind(target.socket);

    sc_start();
    return 0;
}