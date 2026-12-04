#include <systemc>
#include "stack_if.h"

using namespace sc_core;

class stack : public sc_module, public stack_write_if, public stack_read_if
{
private:
    char data[20];
    int top;

public:

    SC_HAS_PROCESS(stack);

    stack(sc_module_name nm)
        : sc_module(nm), top(0)
    {
    }

    bool nb_write(char c) override
    {
        if (top < 20)
        {
            data[top++] = c;
            return true;
        }

        return false;
    }

    void reset() override
    {
        top = 0;
    }

    bool nb_read(char& c) override
    {
        if (top > 0)
        {
            c = data[--top];
            return true;
        }

        return false;
    }

    void register_port(sc_port_base& port_, const char* if_typename_) override
    {
        std::cout << "binding " << port_.name() << " to interface: " << if_typename_ << std::endl;
    }
};
