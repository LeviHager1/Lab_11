CXX=g++
CXXFLAGS=-std=c++17 -Wall -O2
OBJS=main.o Matrix.o
TARGET=lab11

all: $(TARGET)
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $<

clean:
	rm -f $(OBJS) $(TARGET)
