# Makefile for Template Method Design Pattern Examples
# =====================================================
# Uses C++20 standard

CXX := g++
CXXFLAGS := -std=c++20 -Wall -Wextra -Wpedantic -O2

# Source files
SOURCES := main.cpp \
           data_mining.cpp \
           game_ai.cpp \
           build_system.cpp \
           test_framework.cpp \
           network_protocol.cpp \
           modern_crtp.cpp

# Object files
OBJECTS := $(SOURCES:.cpp=.o)

# Header files (for dependency tracking)
HEADERS := compat.hpp \
           data_mining.hpp \
           game_ai.hpp \
           build_system.hpp \
           test_framework.hpp \
           network_protocol.hpp \
           modern_crtp.hpp \
           modern_crtp.tpp

# Target executable
TARGET := template_method_demo

# Default target
all: $(TARGET)

# Link object files to create executable
$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $@ $^

# Compile source files to object files
%.o: %.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -c -o $@ $<

# Run the demo
run: $(TARGET)
	./$(TARGET)

# Clean build artifacts
clean:
	rm -f $(OBJECTS) $(TARGET)

# Rebuild everything
rebuild: clean all

# Show help
help:
	@echo "Template Method Design Pattern - Build Targets"
	@echo "==============================================="
	@echo ""
	@echo "  make          - Build the demo executable"
	@echo "  make run      - Build and run the demo"
	@echo "  make clean    - Remove build artifacts"
	@echo "  make rebuild  - Clean and rebuild"
	@echo "  make help     - Show this help message"
	@echo ""
	@echo "Requirements: g++ with C++20 support (GCC 10+)"

.PHONY: all run clean rebuild help
