CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic -O2

TARGETS =
OBJS =

all: $(TARGETS)

clean:
	rm -f $(OBJS) $(TARGETS)

distclean: clean
	rm -f symulacja.log magazyn_stan.dat

.PHONY: all clean distclean