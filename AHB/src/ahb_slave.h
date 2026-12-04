
#include <systemc>
#include <array>
#include <cstdint>

using namespace sc_core;
using namespace sc_dt;

SC_MODULE(AHB_Slave)
{
    // Clock and reset
    sc_in<bool> HCLK;
    sc_in<bool> HRESETn;

    // Address/control inputs
    sc_in<bool> HSEL;
    sc_in<sc_uint<32>> HADDR;
    sc_in<sc_uint<2>> HTRANS;
    sc_in<bool> HWRITE;
    sc_in<sc_uint<3>> HSIZE;

    // Write data input
    sc_in<sc_uint<32>> HWDATA;

    // Slave response outputs
    sc_out<sc_uint<32>> HRDATA;
    sc_out<bool> HREADYOUT;
    sc_out<sc_uint<1>> HRESP;

    // Simple word-addressed memory
    static constexpr unsigned int MEM_WORDS = 256;
    std::array<uint32_t, MEM_WORDS> memory;

    // Registers holding the accepted address phase
    sc_signal<sc_uint<32>> addr_reg;
    sc_signal<bool> write_reg;
    sc_signal<sc_uint<3>> size_reg;
    sc_signal<bool> transfer_valid;

    // Constructor
    SC_CTOR(AHB_Slave)
    {
        memory.fill(0);

        SC_METHOD(sequential_logic);
        sensitive << HCLK.pos();
        dont_initialize();
    }

    void sequential_logic()
    {
        if (!HRESETn.read())
        {
            addr_reg.write(0);
            write_reg.write(false);
            size_reg.write(0);
            transfer_valid.write(false);

            HRDATA.write(0);
            HREADYOUT.write(true);
            HRESP.write(0);
            return;
        }

        // This starter slave never inserts wait states.
        HREADYOUT.write(true);
        HRESP.write(0); // OKAY

        // Complete the previous transfer's data phase.
        if (transfer_valid.read())
        {
            uint32_t address = addr_reg.read().to_uint();
            unsigned int index = address / 4;

            if (index < MEM_WORDS)
            {
                if (write_reg.read())
                {
                    // Write data belongs to the previous
                    // accepted address phase.
                    memory[index] = HWDATA.read().to_uint();

                    std::cout << sc_time_stamp()
                              << " [SLAVE] WRITE"
                              << " address=0x" << std::hex << address
                              << " data=0x" << HWDATA.read().to_uint()
                              << std::dec << std::endl;
                }
                else
                {
                    // Read data is made available for the
                    // current data phase.
                    HRDATA.write(memory[index]);

                    std::cout << sc_time_stamp()
                              << " [SLAVE] READ"
                              << " address=0x" << std::hex << address
                              << " data=0x" << memory[index]
                              << std::dec << std::endl;
                }
            }
            else
            {
                std::cout << sc_time_stamp()
                          << " [SLAVE] ERROR: address out of range"
                          << std::endl;
                HRESP.write(1); // ERROR
            }
        }

        // Accept the current address phase when HREADY is high.
        // In this single-slave model, HREADYOUT is always high.
        bool valid_transfer = (HTRANS.read().to_uint() & 0x2) != 0;

        if (HSEL.read() && valid_transfer)
        {
            addr_reg.write(HADDR.read());
            write_reg.write(HWRITE.read());
            size_reg.write(HSIZE.read());
            transfer_valid.write(true);

            std::cout << sc_time_stamp()
                      << " [SLAVE] ADDRESS PHASE"
                      << " address=0x" << std::hex
                      << HADDR.read().to_uint()
                      << " write=" << HWRITE.read()
                      << std::dec << std::endl;
        }
        else
        {
            transfer_valid.write(false);
        }
    }
};