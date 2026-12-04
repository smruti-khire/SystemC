
#include <systemc>
#include "ahb_types.h"

using namespace sc_core;
using namespace sc_dt;

SC_MODULE(AHB_Master)
{
    // Clock and reset
    sc_in<bool> HCLK;
    sc_in<bool> HRESETn;

    // Address/control outputs
    sc_out<sc_uint<32>> HADDR;
    sc_out<sc_uint<2>>  HTRANS;
    sc_out<bool>        HWRITE;
    sc_out<sc_uint<3>>  HSIZE;
    sc_out<sc_uint<3>>  HBURST;

    // Write data output
    sc_out<sc_uint<32>> HWDATA;

    // Response inputs
    sc_in<bool>         HREADY;
    sc_in<sc_uint<1>>   HRESP;
    sc_in<sc_uint<32>>  HRDATA;

    // Constructor
    SC_CTOR(AHB_Master)
    {
        SC_THREAD(run);
    }

    // Master transaction process
    void run()
    {
        // Initialize outputs
        HADDR.write(0);
        HTRANS.write(IDLE);
        HWRITE.write(false);
        HSIZE.write(WORD);
        HBURST.write(SINGLE);
        HWDATA.write(0);

        // Wait for reset release
        while (!HRESETn.read())
            wait(HRESETn.posedge_event());

        wait(HCLK.negedge_event());

        // Perform write
        write_transaction(
            0x100,
            0x12345678
        );

        // Perform read
        read_transaction(0x100);

        // End simulation stimulus
        HTRANS.write(IDLE);

        std::cout << sc_time_stamp()
                  << " [MASTER] All transactions completed"
                  << std::endl;
    }

    // Write transaction
    void write_transaction(
        uint32_t address,
        uint32_t data)
    {
        std::cout << sc_time_stamp()
                  << " [MASTER] WRITE request"
                  << std::endl;

        // ADDRESS PHASE
        HADDR.write(address);
        HWRITE.write(true);
        HTRANS.write(NONSEQ);
        HSIZE.write(WORD);
        HBURST.write(SINGLE);

        // Wait until address is accepted
        wait(HCLK.posedge_event());

        while (!HREADY.read())
        {
            wait(HCLK.negedge_event());
            wait(HCLK.posedge_event());
        }

        // DATA PHASE
        wait(HCLK.negedge_event());

        HTRANS.write(IDLE);
        HWDATA.write(data);

        // Wait until data phase completes
        wait(HCLK.posedge_event());

        while (!HREADY.read())
        {
            wait(HCLK.negedge_event());
            wait(HCLK.posedge_event());
        }

        // Check response
        if (HRESP.read() == OKAY)
        {
            std::cout << sc_time_stamp()
                      << " [MASTER] WRITE completed"
                      << std::endl;
        }
        else
        {
            std::cout << sc_time_stamp()
                      << " [MASTER] WRITE ERROR"
                      << std::endl;
        }
    }

    // Read transaction
    void read_transaction(uint32_t address)
    {
        std::cout << sc_time_stamp()
                  << " [MASTER] READ request"
                  << std::endl;

        // ADDRESS PHASE
        wait(HCLK.negedge_event());

        HADDR.write(address);
        HWRITE.write(false);
        HTRANS.write(NONSEQ);
        HSIZE.write(WORD);
        HBURST.write(SINGLE);

        // Wait until address is accepted
        wait(HCLK.posedge_event());

        while (!HREADY.read())
        {
            wait(HCLK.negedge_event());
            wait(HCLK.posedge_event());
        }

        // DATA PHASE
        wait(HCLK.negedge_event());

        HTRANS.write(IDLE);

        // Wait for read data completion
        wait(HCLK.posedge_event());

        while (!HREADY.read())
        {
            wait(HCLK.negedge_event());
            wait(HCLK.posedge_event());
        }

        // Capture read data
        uint32_t read_data = HRDATA.read().to_uint();

        if (HRESP.read() == OKAY)
        {
            std::cout << sc_time_stamp()
                      << " [MASTER] READ data = 0x"
                      << std::hex << read_data
                      << std::dec << std::endl;
        }
        else
        {
            std::cout << sc_time_stamp()
                      << " [MASTER] READ ERROR"
                      << std::endl;
        }
    }
};

