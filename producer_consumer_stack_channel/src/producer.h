#include <systemc>
#include "stack_if.h"

using namespace sc_core;

class producer : public sc_module
{
public:

    sc_port<stack_write_if> out;
    sc_in<bool> Clock;

    void do_writes()
    {
        int i = 0;

        const char TestString[] = "Hallo,     This Will Be Reversed";

        const int length = sizeof(TestString) - 1;

        while (true)
        {
            wait();

            char c = TestString[i];

            if (out->nb_write(c))
            {
                std::cout << "W " << c << " at " << sc_time_stamp() << std::endl;
            }
            else
            {
                std::cout << "Stack FULL at " << sc_time_stamp() << std::endl;
            }

            i = (i + 1) % length;
        }
    }

    SC_CTOR(producer)
    {
        SC_THREAD(do_writes);
        sensitive << Clock.pos();
        dont_initialize();
    }
};