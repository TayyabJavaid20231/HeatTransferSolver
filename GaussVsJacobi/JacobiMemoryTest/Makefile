CXX = g++
CXXFLAGS = -pg

out: main.o Grid.o Boundary.o Solver.o
	$(CXX) 	-o out main.o Grid.o Boundary.o Solver.o $(CXXFLAGS)

main.o: main.cpp Grid.h Boundary.h Solver.h
	$(CXX) 	-c -o main.o main.cpp $(CXXFLAGS)
	
Grid.o: Grid.cpp
	$(CXX) 	-c -o Grid.o Grid.cpp $(CXXFLAGS)
	
Boundary.o: Boundary.cpp 
	$(CXX) 	-c -o Boundary.o Boundary.cpp $(CXXFLAGS)
	
Solver.o: Solver.cpp
	$(CXX) 	-c -o Solver.o Solver.cpp $(CXXFLAGS)
	
clean:
	rm main.o Grid.o Boundary.o Solver.o out
