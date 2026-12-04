#pragma once

#include <systemc>
using namespace sc_core;

class stack_write_if : virtual public sc_interface
{
public:
    virtual bool nb_write(char c) = 0;
    virtual void reset() = 0;
};

class stack_read_if : virtual public sc_interface
{
public:
    virtual bool nb_read(char& c) = 0;
};
