CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall
LDLIBS = -lcryptopp
TARGET = hash_prog
SRC = hash.cpp

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDLIBS)

clean:
	rm -f $(TARGET)

.PHONY: all clean
