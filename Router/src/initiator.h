#include <systemc>
#include <tlm>
#include <tlm_utils/simple_initiator_socket.h>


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

    SC_CTOR(Initiator)
    :socket("socket")
    {
        SC_THREAD(run);
    }

    void run()
    {
        tlm_generic_payload* trans = new tlm_generic_payload;
        sc_time delay = sc_time(10, SC_NS);
        int data = 5;

        tlm_command cmd = TLM_WRITE_COMMAND;
    
        trans->set_command( cmd );
        trans->set_address( 0x10 );
        trans->set_data_ptr( reinterpret_cast<unsigned char*>(&data) );
        trans->set_data_length( 4 );
        trans->set_streaming_width( 4 ); 
        trans->set_byte_enable_ptr( 0 ); 
        trans->set_dmi_allowed( false ); 
        trans->set_response_status( tlm::TLM_INCOMPLETE_RESPONSE ); 

        cout << "\n"
         << sc_time_stamp()
         << " [INITIATOR] Sending transaction "
         << "    Command : WRITE "
         << "    Address : 0x" << hex << trans->get_address() << " "
         << "    Data    : " << dec << data << "\n";

        socket->b_transport( *trans, delay );  

        cout << sc_time_stamp()
         << " [INITIATOR] Transaction returned Response OK : "
         << (trans->is_response_ok() ? "YES" : "NO") << "\n";

        if ( trans->is_response_error() )
        {
          char txt[100];
          sprintf(txt, "Error from b_transport, response status = %s",trans->get_response_string().c_str());
          SC_REPORT_ERROR("TLM-2", txt);

        }

        wait(10,SC_NS);

    }
};