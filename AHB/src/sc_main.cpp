
#include <systemc>
#include "ahb_top.cpp"

using namespace sc_core;

int sc_main(int argc, char* argv[])
{
    // Create a 10 ns clock
    sc_clock HCLK(
        "HCLK",
        10,
        SC_NS
    );

    // Create active-low reset
    sc_signal<bool> HRESETn;

    // Instantiate top-level design
    AHB_Top top("AHB_Top");

    // Connect clock and reset
    top.HCLK(HCLK);
    top.HRESETn(HRESETn);

    // Assert reset
    HRESETn.write(false);

    std::cout << "Starting AHB-Lite simulation..."
              << std::endl;

    sc_start(20, SC_NS);

    // Deassert reset
    HRESETn.write(true);

    std::cout << "Reset deasserted at "
              << sc_time_stamp()
              << std::endl;

    // Run the simulation
    sc_start(200, SC_NS);

    std::cout << "AHB-Lite simulation completed at "
              << sc_time_stamp()
              << std::endl;

    return 0;
}
