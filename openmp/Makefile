CXX = g++
CXXFLAGS = -std=c++11 -Wall -g -I./ -fopenmp
LDFLAGS = -fopenmp
SRCS = main.cpp genetic_algorithm.cpp
OBJS = $(SRCS:.cpp=.o)
TARGET = openmp_version

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(LDFLAGS) $(OBJS) -o $(TARGET)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

run: $(TARGET)
	./$(TARGET)