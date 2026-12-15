CXX = clang++
CXXFLAGS = -std=c++20 -Wall -Wextra -O2 
LDFLAGS = -std=c++20 -O2
TARGET = case++
SRC = \
main.cpp \
library_binding.cpp \
libloader_sup.cpp
OBJ = $(SRC:%.cpp=build_trash/%.o)

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) -o $@ $^ $(LDFLAGS)

build_trash/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) -c -o $@ $< $(CXXFLAGS)

install_local: $(TARGET)
	@mkdir -p $$HOME/.local/bin
	cp $(TARGET) $$HOME/.local/bin

release:
	mkdir -p releases/dep
	cp libraries/*.so releases/dep
	cp case++ releases/dep

libs:
	cd libraries && make

clean:
	rm -rf build_trash
	rm -f $(TARGET)

.PHONY: all run clean

