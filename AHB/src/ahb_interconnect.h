#include <systemc>

using namespace sc_core;
using namespace sc_dt;

SC_MODULE(AHB_Interconnect)
{
    sc_in<sc_uint<32>> HADDR_M;
    sc_in<sc_uint<2>> HTRANS_M;
    sc_in<bool> HWRITE_M;
    sc_in<sc_uint<3>> HSIZE_M;
    sc_in<sc_uint<3>> HBURST_M;
    sc_in<sc_uint<32>> HWDATA_M;

    sc_out<bool> HSEL_S;
    sc_out<sc_uint<32>> HADDR_S;
    sc_out<sc_uint<2>> HTRANS_S;
    sc_out<bool> HWRITE_S;
    sc_out<sc_uint<3>> HSIZE_S;
    sc_out<sc_uint<3>> HBURST_S;
    sc_out<sc_uint<32>> HWDATA_S;

    sc_in<sc_uint<32>> HRDATA_S;
    sc_in<bool> HREADYOUT_S;
    sc_in<sc_uint<1>> HRESP_S;

    sc_out<sc_uint<32>> HRDATA_M;
    sc_out<bool> HREADY_M;
    sc_out<sc_uint<1>> HRESP_M;

    SC_CTOR(AHB_Interconnect)
    {
        SC_METHOD(route_signals);
        sensitive << HADDR_M << HTRANS_M << HWRITE_M
                  << HSIZE_M << HBURST_M << HWDATA_M
                  << HRDATA_S << HREADYOUT_S << HRESP_S;
    }

    void route_signals()
    {
        // Forward master address/control and write data.
        HADDR_S.write(HADDR_M.read());
        HTRANS_S.write(HTRANS_M.read());
        HWRITE_S.write(HWRITE_M.read());
        HSIZE_S.write(HSIZE_M.read());
        HBURST_S.write(HBURST_M.read());
        HWDATA_S.write(HWDATA_M.read());

        // Decode the address for the single memory slave.
        uint32_t address = HADDR_M.read().to_uint();

        bool selected =
            (address >= 0x00000000 &&
             address <= 0x000003FF);

        HSEL_S.write(selected);

        // Return slave response signals to the master.
        HRDATA_M.write(HRDATA_S.read());
        HREADY_M.write(HREADYOUT_S.read());
        HRESP_M.write(HRESP_S.read());
    }
};
