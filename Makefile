
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra
TARGET = treeclicker.exe
SOURCES = main.cpp Player.cpp Building.cpp

all:
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET)
