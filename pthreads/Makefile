CXX = g++
CXXFLAGS = -std=c++17 -Wall -g -I./
SRCS = main.cpp genetic_algorithm.cpp thread_data.cpp custom_semaphore.cpp
OBJS = $(SRCS:.cpp=.o)
TARGET = pthreads_version

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $(TARGET)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

run: $(TARGET)
	./$(TARGET)