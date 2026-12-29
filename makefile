CPR = g++

CFLAGS =  -std=c++20 -F /Library/Frameworks -framework SDL3 -Wl,-rpath,/Library/Frameworks -Wl,-rpath,@executable_path/../Frameworks

TARGET = main

SRC = spincube.cpp

EX = bricks

all: 
	$(CPR) $(SRC) $(CFLAGS) -o $(EX)

clean:
	rm -f $(EX) *.o