CXX = clang++
CXXFLAGS = -Wall -Wextra -std=c++17 -Iinclude

# Added src/file_ops.cpp to the build list
SRC = src/main.cpp src/matrix_ops.cpp src/crypto_engine.cpp src/file_ops.cpp
OBJ = $(SRC:.cpp=.o)
TARGET = encryptor

$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJ)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f src/*.o $(TARGET)
