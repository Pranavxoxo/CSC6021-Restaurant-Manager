# Restaurant Table, Order & Kitchen Queue Manager
# CSC-6021 - Pranav Anil Singh
#
#   make          build the application  -> bin/restaurant
#   make tests    build and run every test suite
#   make run      build and launch the application
#   make clean    remove build output
#
# -Wall -Wextra are on by default: the project is required to compile clean,
# and a warning here is treated as a defect.

CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -O2
INCLUDES := -Iinclude

SRCDIR   := src
OBJDIR   := build
BINDIR   := bin
TESTDIR  := tests

APP_SOURCES := $(filter-out $(SRCDIR)/main.cpp, $(wildcard $(SRCDIR)/*.cpp))
APP_OBJECTS := $(patsubst $(SRCDIR)/%.cpp,$(OBJDIR)/%.o,$(APP_SOURCES))
MAIN_OBJECT := $(OBJDIR)/main.o

TEST_SOURCES := $(wildcard $(TESTDIR)/*.cpp)
TEST_BINARIES:= $(patsubst $(TESTDIR)/%.cpp,$(BINDIR)/%,$(TEST_SOURCES))

.PHONY: all tests run clean dirs

all: dirs $(BINDIR)/restaurant

dirs:
	@mkdir -p $(OBJDIR) $(BINDIR) data

$(OBJDIR)/%.o: $(SRCDIR)/%.cpp
	@mkdir -p $(OBJDIR)
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

$(BINDIR)/restaurant: $(APP_OBJECTS) $(MAIN_OBJECT)
	@mkdir -p $(BINDIR)
	$(CXX) $(CXXFLAGS) $^ -o $@

$(BINDIR)/%: $(TESTDIR)/%.cpp $(APP_OBJECTS)
	@mkdir -p $(BINDIR)
	$(CXX) $(CXXFLAGS) $(INCLUDES) $< $(APP_OBJECTS) -o $@

tests: dirs $(TEST_BINARIES)
	@echo ""
	@failed=0; \
	for t in $(TEST_BINARIES); do \
	  echo "---- $$t ----"; \
	  ./$$t || failed=1; \
	  echo ""; \
	done; \
	if [ $$failed -eq 0 ]; then echo "ALL TEST SUITES PASSED"; else echo "SOME SUITES FAILED"; exit 1; fi

run: all
	./$(BINDIR)/restaurant

clean:
	rm -rf $(OBJDIR) $(BINDIR)
