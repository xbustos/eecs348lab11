CXX = g++

CXXFLAGS = -Wall

TARGET = matrix_ops

SRC = matrix_ops.cpp

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)


