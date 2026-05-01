# Compiler and flags
CXX := g++
CXXFLAGS := -std=c++17 -Wall -I../include

# Output binary
TARGET := test

# Source file
SRC := test.cpp

# Libraries (relative to this folder)
LIBS := \
	../library-score/libscore.a \
	../library-score-io/libscore_io.a \
	../library-waveform/libwaveform.a \
	../library-audiofiles/libaudiofiles.a

# Build target
all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) $(LIBS) -o $(TARGET)

# Clean build artifacts
clean:
	rm -f $(TARGET)
