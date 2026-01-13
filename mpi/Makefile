CXX = mpic++
CXXFLAGS = -std=c++11 -Wall -g -I./
SRCS = main.cpp genetic_algorithm.cpp
OBJS = $(SRCS:.cpp=.o)
TARGET = mpi_version

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $(TARGET)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

run: $(TARGET)
	mpirun -np 1 ./$(TARGET)