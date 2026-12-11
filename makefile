OBJ:= $(patsubst %.c,%.o, $(wildcard *.c))
LSB_Steganography.exe: $(OBJ)
	gcc -o $@ $^
clean:
	rm *.o *.exe