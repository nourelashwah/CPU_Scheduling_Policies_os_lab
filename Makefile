CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2

# every object file of the program (one per .cpp)
OBJS = main.o process.o input.o scheduling_A.o scheduling_B.o output.o stats.o

# link all objects 
lab6: $(OBJS)
	$(CXX) $(CXXFLAGS) -o lab6 $(OBJS)

# compile any .cpp into its .o (rebuilt if a header changes)
%.o: %.cpp process.h scheduling.h output.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

# run all test cases
test: lab6
	@for in in testcases/*-input.txt; do \
		out=$${in%-input.txt}-output.txt; \
		if ./lab6 < $$in | diff -q $$out - > /dev/null; \
		then echo "PASS $$in"; else echo "FAIL $$in"; fi; \
	done

clean:
	rm -f *.o lab6

.PHONY: test clean