#include <systemc>
#include <tlm>
#include <tlm_utils/simple_initiator_socket.h>
#include <tlm_utils/peq_with_cb_and_phase.h>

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
    tlm_utils::simple_initiator_socket<Initiator> socket;
    tlm::tlm_generic_payload* request_in_progress;
    sc_event end_request_event;
    peq_with_cb_and_phase<Initiator> m_peq;

    static const int NUM_TRANSACTIONS = 5;
    // Payloads and their data remain alive throughout simulation.
    array<tlm_generic_payload, NUM_TRANSACTIONS> transactions;
    array<int, NUM_TRANSACTIONS> data;

    SC_CTOR(Initiator)
    : socket("socket") 
    , request_in_progress(0)
    , m_peq(this, &Initiator::peq_cb)
    {
        socket.register_nb_transport_bw(this, &Initiator::nb_transport_bw);

        SC_THREAD(run);
    }

    void run()
    {
        tlm_phase phase;
        sc_time delay = SC_ZERO_TIME;

        for (int i = 0; i < NUM_TRANSACTIONS; i++)
        {
            tlm_generic_payload& trans = transactions[i];
            data[i] = 5 + i;

            trans.set_command(TLM_WRITE_COMMAND);
            trans.set_address(0x10 + (i * 4));
            trans.set_data_ptr(reinterpret_cast<unsigned char*>(&data[i]));
            trans.set_data_length(sizeof(int));
            trans.set_streaming_width(sizeof(int));
            trans.set_byte_enable_ptr(nullptr);
            trans.set_dmi_allowed(false);
            trans.set_response_status(TLM_INCOMPLETE_RESPONSE);

            // Wait until the previous request has been accepted
            if (request_in_progress != nullptr)
            {
                wait(end_request_event);
            }

            request_in_progress = &trans;

            phase = BEGIN_REQ;
            delay = SC_ZERO_TIME;

            cout << "\n[" << sc_time_stamp()
                 << "] Initiator: Sending BEGIN_REQ"
                 << " | Transaction = " << i
                 << " | Address = 0x" << hex
                 << trans.get_address() << dec
                 << " | Data = " << data[i]
                 << endl;

            tlm_sync_enum status;

            status = socket->nb_transport_fw(
                trans, phase, delay);

            if (status == TLM_UPDATED)
            {
                cout << "[" << sc_time_stamp()
                     << "] Initiator: Received TLM_UPDATED"
                     << endl;

                m_peq.notify(trans, phase, delay);
            }
            else if (status == TLM_COMPLETED)
            {
                cout << "[" << sc_time_stamp()
                     << "] Initiator: Transaction completed immediately"
                     << endl;

                request_in_progress = nullptr;
            }
            else
            {
                cout << "[" << sc_time_stamp()
                     << "] Initiator: Request accepted"
                     << endl;
            }
        }
    }


    virtual tlm_sync_enum nb_transport_bw(tlm_generic_payload&trans, tlm_phase& phase, sc_time& delay)
    {
        cout << "[" << sc_time_stamp()
             << "] Initiator: Backward transport received"
             << " | Phase = " << phase
             << " | Address = 0x" << hex
             << trans.get_address() << dec
             << endl;

        m_peq.notify( trans, phase, delay );
        return tlm::TLM_ACCEPTED;
    }

    void peq_cb(
        tlm_generic_payload& trans,
        const tlm_phase& phase)
    {
        if (phase == END_REQ)
        {
            cout << "[" << sc_time_stamp()
                 << "] Initiator: END_REQ received"
                 << " | Address = 0x" << hex
                 << trans.get_address() << dec
                 << endl;

            if (&trans == request_in_progress)
            {
                request_in_progress = nullptr;
                end_request_event.notify(SC_ZERO_TIME);
            }
        }

        else if (phase == BEGIN_RESP)
        {
            cout << "[" << sc_time_stamp()
                 << "] Initiator: BEGIN_RESP received"
                 << " | Address = 0x" << hex
                 << trans.get_address() << dec
                 << " | Response = "
                 << trans.get_response_string()
                 << endl;

            if (&trans == request_in_progress)
            {
                request_in_progress = nullptr;
                end_request_event.notify(SC_ZERO_TIME);
            }

            // Send END_RESP to Target
            tlm_phase fw_phase = END_RESP;

            sc_time delay = sc_time(10, SC_NS);

            cout << "[" << sc_time_stamp()
                 << "] Initiator: Sending END_RESP"
                 << " | Address = 0x" << hex
                 << trans.get_address() << dec
                 << endl;

            socket->nb_transport_fw(
                trans, fw_phase, delay);
        }

        else
        {
            SC_REPORT_FATAL(
                "TLM-2",
                "Illegal transaction phase received by Initiator");
        }
    }

};