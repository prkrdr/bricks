CPR = g++

CFLAGS =  -std=c++20 -F /Library/Frameworks -framework SDL3  -Wl,-rpath,/Library/Frameworks -Wl,-rpath,@executable_path/../Frameworks 
TARGET = main

SRC = bricks.cpp

DEMO = cube.cpp

EX = bricks
ED = spin

all: 
	$(CPR) $(SRC) $(CFLAGS) -o $(EX)

clean:
	rm -f $(EX) *.o

run:
	$(CPR) $(SRC) $(CFLAGS) -o $(EX)
	./$(EX)

demo:
	$(CPR) $(DEMO) $(CFLAGS) -o $(ED)