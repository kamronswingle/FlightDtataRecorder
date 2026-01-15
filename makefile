# Flight Data Recorder Analysis - Makefile
# Simple compilation of C++ programs

# Compiler settings
CXX = g++
CXXFLAGS = -std=c++14 -Wall -O2

# Executables
PROGRAMS = generator analyzer parser

# Default target - build all programs
.PHONY: all
all: $(PROGRAMS)
	@echo ""
	@echo "=========================================="
	@echo "  All programs compiled successfully!"
	@echo "=========================================="
	@echo ""
	@echo "Usage:"
	@echo "  1. Generate flight data:"
	@echo "     ./generator <profile.json> <output.csv>"
	@echo ""
	@echo "  2. Parse and validate data:"
	@echo "     ./parser <flight_data.csv>"
	@echo ""
	@echo "  3. Analyze flight data:"
	@echo "     ./analyzer <flight_data.csv> <report.txt>"
	@echo ""

# Compile generator
generator: generator.cpp json.hpp
	@echo "Compiling generator..."
	$(CXX) $(CXXFLAGS) generator.cpp -o generator

# Compile analyzer
analyzer: analyzer.cpp
	@echo "Compiling analyzer..."
	$(CXX) $(CXXFLAGS) analyzer.cpp -o analyzer

# Compile parser
parser: parser.cpp
	@echo "Compiling parser..."
	$(CXX) $(CXXFLAGS) parser.cpp -o parser

# Clean build artifacts
.PHONY: clean
clean:
	@echo "Cleaning build artifacts..."
	rm -f $(PROGRAMS)
	@echo "Clean complete!"

# Clean everything including generated data
.PHONY: cleanall
cleanall: clean
	@echo "Cleaning data directories..."
	rm -rf data/ reports/ visualizations/
	@echo "All clean!"

# Help target
.PHONY: help
help:
	@echo "Flight Data Recorder Analysis - Makefile"
	@echo ""
	@echo "Targets:"
	@echo "  make          - Build all programs (default)"
	@echo "  make all      - Build all programs"
	@echo "  make clean    - Remove compiled programs"
	@echo "  make cleanall - Remove programs and generated data"
	@echo "  make help     - Show this help message"
	@echo ""
	@echo "Programs:"
	@echo "  generator - Generate flight data from JSON profiles"
	@echo "  analyzer  - Analyze flight data and detect anomalies"
	@echo "  parser    - Parse and validate CSV flight data"