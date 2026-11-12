CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -I. -MMD -MP
TARGET := adc_system
SRCS := $(wildcard *.cpp)
OBJS := $(SRCS:.cpp=.o)
DEPS := $(OBJS:.o=.d)

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(DEPS) $(TARGET) $(TARGET).exe

# Rebuild a .cpp when any header it includes changes
-include $(DEPS)
