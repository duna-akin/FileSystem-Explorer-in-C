
# makefile

# default target, builds all programs
all: prog_01 prog_02 prog_03

# compile prog_01
prog_01: prog_01.c
	gcc -o prog_01 prog_01.c

# compile prog_02
prog_02: prog_02.c
	gcc -o prog_02 prog_02.c

# compile prog_03
prog_03: prog_03.c
	gcc -o prog_03 prog_03.c

# remove compiled files
clean:
	rm -f prog_01 prog_02 prog_03

# declare non-file targets
.PHONY: all clean

