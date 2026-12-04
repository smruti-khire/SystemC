
#include <systemc>

#include "ahb_master.h"
#include "ahb_interconnect.h"
#include "ahb_slave.h"

SC_MODULE(AHB_Top)
{
    sc_in<bool> HCLK;
    sc_in<bool> HRESETn;

    // Module instances
    AHB_Master master;
    AHB_Interconnect interconnect;
    AHB_Slave slave;

    // Master-to-interconnect signals
    sc_signal<sc_uint<32>> HADDR_M;
    sc_signal<sc_uint<2>>  HTRANS_M;
    sc_signal<bool>        HWRITE_M;
    sc_signal<sc_uint<3>>  HSIZE_M;
    sc_signal<sc_uint<3>>  HBURST_M;
    sc_signal<sc_uint<32>> HWDATA_M;

    // Interconnect-to-slave signals
    sc_signal<bool>        HSEL_S;
    sc_signal<sc_uint<32>> HADDR_S;
    sc_signal<sc_uint<2>>  HTRANS_S;
    sc_signal<bool>        HWRITE_S;
    sc_signal<sc_uint<3>>  HSIZE_S;
    sc_signal<sc_uint<3>>  HBURST_S;
    sc_signal<sc_uint<32>> HWDATA_S;

    // Slave-to-interconnect response signals
    sc_signal<sc_uint<32>> HRDATA_S;
    sc_signal<bool>        HREADYOUT_S;
    sc_signal<sc_uint<1>>  HRESP_S;

    // Interconnect-to-master response signals
    sc_signal<sc_uint<32>> HRDATA_M;
    sc_signal<bool>        HREADY_M;
    sc_signal<sc_uint<1>>  HRESP_M;

    SC_CTOR(AHB_Top)
        : master("master"),
          interconnect("interconnect"),
          slave("slave")
    {
        // Master clock and reset
        master.HCLK(HCLK);
        master.HRESETn(HRESETn);

        // Master outputs
        master.HADDR(HADDR_M);
        master.HTRANS(HTRANS_M);
        master.HWRITE(HWRITE_M);
        master.HSIZE(HSIZE_M);
        master.HBURST(HBURST_M);
        master.HWDATA(HWDATA_M);

        // Master inputs
        master.HRDATA(HRDATA_M);
        master.HREADY(HREADY_M);
        master.HRESP(HRESP_M);

        // Interconnect master-side inputs
        interconnect.HADDR_M(HADDR_M);
        interconnect.HTRANS_M(HTRANS_M);
        interconnect.HWRITE_M(HWRITE_M);
        interconnect.HSIZE_M(HSIZE_M);
        interconnect.HBURST_M(HBURST_M);
        interconnect.HWDATA_M(HWDATA_M);

        // Interconnect slave-side outputs
        interconnect.HSEL_S(HSEL_S);
        interconnect.HADDR_S(HADDR_S);
        interconnect.HTRANS_S(HTRANS_S);
        interconnect.HWRITE_S(HWRITE_S);
        interconnect.HSIZE_S(HSIZE_S);
        interconnect.HBURST_S(HBURST_S);
        interconnect.HWDATA_S(HWDATA_S);

        // Interconnect response inputs
        interconnect.HRDATA_S(HRDATA_S);
        interconnect.HREADYOUT_S(HREADYOUT_S);
        interconnect.HRESP_S(HRESP_S);

        // Interconnect response outputs
        interconnect.HRDATA_M(HRDATA_M);
        interconnect.HREADY_M(HREADY_M);
        interconnect.HRESP_M(HRESP_M);

        // Slave clock and reset
        slave.HCLK(HCLK);
        slave.HRESETn(HRESETn);

        // Slave inputs
        slave.HSEL(HSEL_S);
        slave.HADDR(HADDR_S);
        slave.HTRANS(HTRANS_S);
        slave.HWRITE(HWRITE_S);
        slave.HSIZE(HSIZE_S);
        slave.HWDATA(HWDATA_S);

        // Slave outputs
        slave.HRDATA(HRDATA_S);
        slave.HREADYOUT(HREADYOUT_S);
        slave.HRESP(HRESP_S);
    }
};