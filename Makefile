CXX = g++
CXXFLAGS = -O2 -Wall -std=c++17
GTK = $(shell pkg-config --cflags --libs gtk+-3.0)

calculadora: calculadora.cpp
$(CXX) $(CXXFLAGS) -o calculadora calculadora.cpp $(GTK)

limpiar:
rm -f calculadora

.PHONY: limpiar
