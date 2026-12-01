CXX = g++
CXXFLAGS = -Wall -Wextra -pedantic-errors -std=c++17

TARGET = dispatch_sim
SRCS = main.cpp Courier.cpp Order.cpp DispatchEngine.cpp Storage.cpp
OBJS = $(SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)
