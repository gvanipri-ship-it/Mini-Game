# ─────────────────────────────────────────────
#  Makefile – Mini Game Collection
#  Supports Linux, macOS, and Windows (MinGW)
# ─────────────────────────────────────────────

CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
TARGET   = MiniGames
SRCS     = main.cpp src/menu.cpp src/tictactoe.cpp src/snake.cpp
OBJS     = $(SRCS:.cpp=.o)

# Default target
all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)
	@echo "Build successful! Run with: ./$(TARGET)"

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET) $(TARGET).exe

.PHONY: all clean
