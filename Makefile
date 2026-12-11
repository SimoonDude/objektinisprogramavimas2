CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2

TARGET = studentai
SOURCES = 2uzd.cpp Studentas.cpp Papildai.cpp
HEADERS = Papildai.hpp Studentas.hpp Dict.h
TEST_TARGET = studentas_tests
TEST_SOURCES = tests/studentas_test.cpp Studentas.cpp Papildai.cpp
TEST_HEADERS = tests/doctest.h Studentas.hpp Zmogus.hpp Dict.h Papildai.hpp

$(TARGET): $(SOURCES) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET)

$(TEST_TARGET): $(TEST_SOURCES) $(TEST_HEADERS)
	$(CXX) $(CXXFLAGS) -Itests $(TEST_SOURCES) -o $(TEST_TARGET)

.PHONY: all clean test docs
all: $(TARGET)

test: $(TEST_TARGET)
	./$(TEST_TARGET)

docs:
	doxygen Doxyfile

clean:
	rm -f $(TARGET) $(TEST_TARGET)
