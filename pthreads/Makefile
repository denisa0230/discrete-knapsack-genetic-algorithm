CXX = g++
CXXFLAGS = -std=c++17 -Wall -g -I./
LDFLAGS = -lpthread
SRCS = main.cpp genetic_algorithm.cpp thread_data.cpp
OBJS = $(SRCS:.cpp=.o)
TARGET = pthreads_version

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $(TARGET) $(LDFLAGS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

run: $(TARGET)
	./$(TARGET)