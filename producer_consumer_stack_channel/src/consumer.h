#include <systemc>
#include "stack_if.h"

using namespace sc_core;

class consumer : public sc_module
{
public:

    sc_port<stack_read_if> in;
    sc_in<bool> Clock;

    void do_reads()
    {
        char c;

        while (true)
        {
            wait();

            if (in->nb_read(c))
            {
                std::cout << "R " << c << " at " << sc_time_stamp() << std::endl;
            }
            else
            {
                std::cout << "Stack EMPTY at " << sc_time_stamp() << std::endl;
            }
        }
    }

    SC_CTOR(consumer)
    {
        SC_THREAD(do_reads);
        sensitive << Clock.pos();
        dont_initialize();
    }
};