# Makefile for DBMS Project

# Compiler and flags
CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -O2
DEBUG_FLAGS = -g -DDEBUG

# Source files
SOURCES = ExFile/main.cpp DynamicArrays.cpp SLList.cpp DLList.cpp Stack.cpp Queue.cpp rbtree.cpp set.cpp
HEADERS = DynamicArrays.h SLList.h DLList.h Stack.h Queue.h rbtree.h set.h

# Object files
OBJECTS = $(SOURCES:.cpp=.o)

# Executable name
TARGET = containers

# Default target
all: $(TARGET)

# Create executable
$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJECTS)

# Compile source files to object files
%.o: %.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Debug build
debug: CXXFLAGS += $(DEBUG_FLAGS)
debug: $(TARGET)

# Clean build files
clean:
	rm -f $(OBJECTS) $(TARGET) *.gch

# Install (copy to /usr/local/bin)
install: $(TARGET)
	sudo cp $(TARGET) /usr/local/bin/

# Uninstall
uninstall:
	sudo rm -f /usr/local/bin/$(TARGET)

# Run tests
test: $(TARGET)
	@echo "Running basic tests..."
	./$(TARGET) --file test.data --query 'SPUSH mystack item1'
	./$(TARGET) --file test.data --query 'SPOP mystack'
	./$(TARGET) --file test.data --query 'QPUSH myqueue elem1'
	./$(TARGET) --file test.data --query 'QPOP myqueue'
	@echo "Tests completed."

# Create distribution package
dist: clean
	mkdir -p dbms_project
	cp *.cpp *.h Makefile README.md dbms_project/
	tar -czf dbms_project.tar.gz dbms_project/
	rm -rf dbms_project/

# Dependencies
main.o: ./ExFile/main.cpp DynamicArrays.h SLList.h DLList.h Stack.h Queue.h rbtree.h set.h
DynamicArrays.o: DynamicArrays.cpp DynamicArrays.h
SLList.o: SLList.cpp SLList.h
DLList.o: DLList.cpp DLList.h
Stack.o: Stack.cpp Stack.h
Queue.o: Queue.cpp Queue.h
rbtree.o: rbtree.cpp rbtree.h
set.o: set.cpp set.h

# Phony targets
.PHONY: all clean install uninstall test debug dist