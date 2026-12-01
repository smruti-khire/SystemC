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
    bool dmi_ptr_valid;
    tlm_dmi dmi_data;

    SC_CTOR(Initiator)
        : socket("socket"),
          dmi_ptr_valid(false)
    {
        socket.register_invalidate_direct_mem_ptr(this,&Initiator::invalidate_direct_mem_ptr);

        SC_THREAD(run);
    }

    void run()
    {
        tlm_generic_payload trans;
        sc_time delay = SC_ZERO_TIME;
        int data = 5;

        tlm_command cmd = TLM_WRITE_COMMAND;
        trans.set_command(cmd);
        trans.set_address(0x10);
        trans.set_data_ptr(reinterpret_cast<unsigned char*>(&data));
        trans.set_data_length(4);
        trans.set_response_status(TLM_INCOMPLETE_RESPONSE);
        
        socket->b_transport(trans,delay);

        if (!trans.is_response_ok())
        {
            cout << "[INITIATOR] TLM transaction failed: " << trans.get_response_string() << endl;
            return;
        }

        wait(10,SC_NS);

        if(trans.is_dmi_allowed())
        {
            dmi_ptr_valid = socket->get_direct_mem_ptr(trans, dmi_data);
        }

        if(dmi_ptr_valid)
        {
            uint64_t addr = trans.get_address();
            uint64_t offset = addr - dmi_data.get_start_address();
            unsigned char* dmi_ptr = dmi_data.get_dmi_ptr() + offset;

            //READ using DMI
            if(dmi_data.is_read_allowed())
            {
                cout << sc_time_stamp() << " [INITIATOR] DMI READ address=0x" << hex << addr << "\n";

                memcpy(&data,dmi_ptr,sizeof(int));
                wait(dmi_data.get_read_latency());

                cout << sc_time_stamp() << " [INITIATOR] DMI READ data="<< data << "\n";
            }

            data = 10;

            //Direct Write using DMI
            if(dmi_data.is_write_allowed())
            {
                cout << sc_time_stamp() << " [INITIATOR] DMI WRITE address=0x" << hex << addr << " data =" << data << "\n";

                memcpy(dmi_ptr,&data,sizeof(int));
                wait(dmi_data.get_write_latency());

            }

            //Direct Read using DMI
            if(dmi_data.is_read_allowed())
            {
                cout << sc_time_stamp() << " [INITIATOR] DMI READ address=0x" << hex << addr << "\n";

                memcpy(&data,dmi_ptr,sizeof(int));
                wait(dmi_data.get_read_latency());

                cout << sc_time_stamp() << " [INITIATOR] DMI READ data="<< data << "\n";
            }

        }

    }
    void invalidate_direct_mem_ptr(sc_dt::uint64 start_range, sc_dt::uint64 end_range)
    {
        //Ignore range and invalidate all DMI pointers regardless
        dmi_ptr_valid = false;
        cout << sc_time_stamp() << " [TARGET] DMI invalidated\n";
    }

};