CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall
LDLIBS = -lcryptopp
TARGET = cipher_prog
SRC = cipher.cpp

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDLIBS)

clean:
	rm -f $(TARGET)

.PHONY: all clean
