CXX = /home/tor/llvm-customizations/build/bin/clang++
CXXFLAGS = -g -O0 -Wall -Werror -Wconversion -Wpedantic -Wshadow -Wundef -Wno-error=deprecated-declarations -std=c++23
# -O2
LDLIBS = 

PRGM  = demo
SRCS := demo.cpp
OBJS := $(SRCS:.cpp=.o)
DEPS := $(OBJS:.o=.d)

PRGM  = forget-demo
SRCS := forget-demo.cpp
OBJS := $(SRCS:.cpp=.o)
DEPS := $(OBJS:.o=.d)

.PHONY: all clean

all: $(PRGM)

$(PRGM): $(OBJS)
	$(CXX) $(OBJS) $(LDLIBS) -o $@

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

clean:
	rm -rf $(OBJS) $(DEPS) $(PRGM)

-include $(DEPS)
