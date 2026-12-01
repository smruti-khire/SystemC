#include <systemc>
#include <tlm>
#include <tlm_utils/simple_target_socket.h>
#include <tlm_utils/peq_with_cb_and_phase.h>

#include <array>
#include <cstdint>
#include <iomanip>
#include <iostream>

using namespace std;
using namespace sc_core;
using namespace tlm;
using namespace tlm_utils;

//Target module can handle two pipelined transactions

DECLARE_EXTENDED_PHASE(INTERNAL);

struct Target : sc_module{

    simple_target_socket<Target> socket;
    int   n_trans;
    bool  response_in_progress;
    tlm::tlm_generic_payload*  next_response_pending;
    tlm::tlm_generic_payload*  end_req_pending;
    peq_with_cb_and_phase<Target> m_peq;

    SC_CTOR(Target)
    : socket("socket")
    , n_trans(0)
    , response_in_progress(false)
    , next_response_pending(0)
    , end_req_pending(0)
    , m_peq(this, &Target::peq_cb)
    {
        socket.register_nb_transport_fw(this, &Target::nb_transport_fw);
    }
    
    virtual tlm_sync_enum nb_transport_fw(tlm_generic_payload& trans,tlm_phase& phase,sc_time& delay)
    {
        cout << "[" << sc_time_stamp()
             << "] Target: Forward transport received"
             << " | Phase = " << phase
             << " | Address = 0x" << hex
             << trans.get_address() << dec
             << endl;

        m_peq.notify(trans, phase, delay);

        return TLM_ACCEPTED;
    }

    void peq_cb(tlm_generic_payload& trans, const tlm_phase& phase)
    {
        tlm_sync_enum status;
        switch (phase)
        {
            case BEGIN_REQ:

                cout << "[" << sc_time_stamp()
                     << "] Target: BEGIN_REQ processed"
                     << " | Active transactions = "
                     << n_trans << endl;

                // Target supports two transactions
                if (n_trans == 2)
                {
                    cout << "[" << sc_time_stamp()
                         << "] Target: Pipeline FULL"
                         << " | Deferring END_REQ"
                         << endl;

                    if (end_req_pending != nullptr)
                    {
                        SC_REPORT_FATAL(
                            "TLM-2",
                            "More than one pending END_REQ");
                    }

                    end_req_pending = &trans;
                }
                else
                {
                    status = send_end_req(trans);

                    if (status == TLM_COMPLETED)
                        break;
                }

                break;

            case END_RESP:

                cout << "[" << sc_time_stamp()
                     << "] Target: END_RESP received"
                     << " | Address = 0x" << hex
                     << trans.get_address() << dec
                     << endl;

                if (!response_in_progress)
                {
                    SC_REPORT_FATAL(
                        "TLM-2",
                        "Illegal END_RESP received");
                }

                n_trans--;

                response_in_progress = false;

                // Send the next pending response
                if (next_response_pending != nullptr)
                {
                    tlm_generic_payload* pending =
                        next_response_pending;

                    next_response_pending = nullptr;

                    send_response(*pending);
                }

                // Release the pending request
                if (end_req_pending != nullptr)
                {
                    tlm_generic_payload* pending =
                        end_req_pending;

                    end_req_pending = nullptr;

                    send_end_req(*pending);
                }

                break;

            case END_REQ:
            case BEGIN_RESP:

                SC_REPORT_FATAL(
                    "TLM-2",
                    "Illegal phase received by Target");

                break;

            default:

                if (phase == INTERNAL)
                {
                    cout << "[" << sc_time_stamp()
                         << "] Target: Executing transaction"
                         << " | Address = 0x" << hex
                         << trans.get_address() << dec
                         << endl;

                    tlm_command cmd = trans.get_command();

                    unsigned char* ptr =
                        trans.get_data_ptr();

                    if (cmd == TLM_READ_COMMAND)
                    {
                        cout << "Target: Execute READ"
                             << endl;
                    }
                    else if (cmd == TLM_WRITE_COMMAND)
                    {
                        int value;

                        memcpy(&value, ptr, sizeof(int));

                        cout << "Target: Execute WRITE"
                             << " | Data = " << value
                             << endl;
                    }

                    trans.set_response_status(TLM_OK_RESPONSE);

                    // Only one response can be in progress
                    if (response_in_progress)
                    {
                        if (next_response_pending != nullptr)
                        {
                            SC_REPORT_FATAL("TLM-2", "Two pending responses");
                        }

                        next_response_pending = &trans;
                    }
                    else
                    {
                        send_response(trans);
                    }
                }
                else
                {
                    SC_REPORT_FATAL("TLM-2","Unknown internal phase");
                }

                break;
        }
    }

    tlm_sync_enum send_end_req(tlm_generic_payload& trans)
    {
        tlm_sync_enum status;
        tlm_phase bw_phase = END_REQ;
        tlm_phase int_phase = INTERNAL;

        sc_time delay = sc_time(10, SC_NS);

        cout << "[" << sc_time_stamp()
             << "] Target: Sending END_REQ"
             << " | Address = 0x" << hex
             << trans.get_address() << dec
             << endl;

        status = socket->nb_transport_bw(trans, bw_phase, delay);

        if (status == TLM_COMPLETED)
        {
            return status;
        }

        delay += sc_time(10, SC_NS);

        m_peq.notify(trans, int_phase, delay);

        n_trans++;

        cout << "[" << sc_time_stamp()
             << "] Target: Transaction entered pipeline"
             << " | Active transactions = "
             << n_trans << endl;

        return status;
    }

    void send_response(tlm_generic_payload& trans)
    {
        tlm_sync_enum status;
        tlm_phase bw_phase = BEGIN_RESP;
        sc_time delay = SC_ZERO_TIME;
        response_in_progress = true;

        cout << "[" << sc_time_stamp()
             << "] Target: Sending BEGIN_RESP"
             << " | Address = 0x" << hex
             << trans.get_address() << dec
             << endl;

        status = socket->nb_transport_bw(trans, bw_phase, delay);

        if (status == TLM_UPDATED)
        {
            m_peq.notify(trans, bw_phase, delay);
        }
        else if (status == TLM_COMPLETED)
        {
            n_trans--;

            response_in_progress = false;
        }
    }
};