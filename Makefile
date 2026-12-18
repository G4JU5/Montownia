CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic -O2

TARGETS =
OBJS = ipc_utils.o

all: $(OBJS) $(TARGETS)

ipc_utils.o: ipc_utils.cpp ipc_utils.hpp common.hpp
	$(CXX) $(CXXFLAGS) -c ipc_utils.cpp -o ipc_utils.o

clean:
	rm -f $(OBJS) $(TARGETS)

distclean: clean
	rm -f symulacja.log magazyn_stan.dat

.PHONY: all clean distclean