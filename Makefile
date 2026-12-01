OBJ := $(patsubst %.c,%.o,$(wildcard *.c))
project.exe : $(OBJ)
	gcc -o $@ $^
clean:
	rm *.o *.exe