OBJ:= $(patsubst %.c,%.o, $(wildcard *.c))
LSB_Stegnography.exe: $(OBJ)
	gcc -o $@ $^
clean:
	rm *.o *.exe