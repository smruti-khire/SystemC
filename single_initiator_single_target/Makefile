# Set SYSTEMC_HOME to the root of your SystemC installation.
# Example:
#   export SYSTEMC_HOME=/opt/systemc
#   make
#
# Override compiler/flags if your SystemC build requires different settings.

CXX      ?= g++
SYSTEMC_HOME ?= /usr/local/systemc
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra
CPPFLAGS += -I$(SYSTEMC_HOME)/include
LDFLAGS  += -L$(SYSTEMC_HOME)/lib-linux64
LDLIBS   += -lsystemc -pthread

TARGET = single_initiator_single_target
SRC = src/main.cpp

.PHONY: all run clean
all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $^ -o $@ $(LDFLAGS) $(LDLIBS)

run: $(TARGET)
	LD_LIBRARY_PATH=$(SYSTEMC_HOME)/lib-linux64:$$LD_LIBRARY_PATH ./$(TARGET)

clean:
	rm -f $(TARGET)
