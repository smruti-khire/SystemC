#include <systemc>

using namespace sc_core;
using namespace sc_dt;

struct AHBSignals
{
    // Address and control signals
    sc_signal<sc_uint<32>> HADDR;
    sc_signal<sc_uint<2>>  HTRANS;
    sc_signal<bool>        HWRITE;
    sc_signal<sc_uint<3>>  HSIZE;
    sc_signal<sc_uint<3>>  HBURST;

    // Data signals
    sc_signal<sc_uint<32>> HWDATA;
    sc_signal<sc_uint<32>> HRDATA;

    // Slave selection and response
    sc_signal<bool>        HSEL;
    sc_signal<bool>        HREADY;
    sc_signal<sc_uint<1>>  HRESP;
};