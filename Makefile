CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -I. -MMD -MP
LDFLAGS  := -L. -Wl,-rpath,'$$ORIGIN'
LDLIBS   := -lesin_13.3.0_x86-64

# Course test driver (not included in the repository)
DRIVER   ?= tests/driver_gestterm.cpp
OBJS     := ubicacio.o contenidor.o terminal.o
TESTS    := ubicacio contenidor cataleg terminal

.PHONY: all objs clean tests test-public $(addprefix test-,$(TESTS))

all: driver_gestterm

# Compiles only our own code (no driver needed)
objs: $(OBJS)

driver_gestterm: $(OBJS) $(DRIVER)
	$(CXX) $(CXXFLAGS) $^ $(LDFLAGS) $(LDLIBS) -o $@

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

tests: $(addprefix test-,$(TESTS)) test-public

$(addprefix test-,$(TESTS)): test-%: driver_gestterm
	cd tests && ../driver_gestterm < jp_public_$*.in > /tmp/out_$* && diff -u jp_public_$*.res /tmp/out_$*

test-public: driver_gestterm
	cd tests && ../driver_gestterm < jp_public.in > /tmp/out_public && diff -u jp_public.res /tmp/out_public

clean:
	$(RM) $(OBJS) $(OBJS:.o=.d) driver_gestterm

-include $(OBJS:.o=.d)
