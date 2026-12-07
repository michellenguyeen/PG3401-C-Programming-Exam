# MAKEFILE - OPPGAVE 2

# henviser til include-mappe
INCLDIR = ./include
CC = gcc
CFLAGS = -O2
CFLAGS += -I$(INCLDIR) -std=c89 -Wall # Jeg bruker C89-flagg for aa kompilere kode etter C89-standard

# henviser til obj-mappe
OBJDIR = obj

# henviser til en fil.h i include-mappe
_DEPS = task2_program.h
DEPS = $(patsubst %,$(INCLDIR)/%,$(_DEPS))

# endre paa fil.o til filnavnet som skal kompileres
_OBJS = task2_program.o task2_abun.o task2_cube.o task2_def.o task2_fib.o task2_kvad.o task2_odd.o task2_perf.o task2_prim.o
OBJS = $(patsubst %,$(OBJDIR)/%,$(_OBJS))

$(OBJDIR)/%.o: %.c $(DEPS)
	$(CC) -c -o $@ $< $(CFLAGS)
	
# maa bytte ut fil med filnavnet til kompilert fil
# deretter kjore etterpaa med ./fil
task2_program: $(OBJS)
	gcc -o $@ $^ $(CFLAGS) -lm
	
.PHONY: clean

clean:
	rm -f $(OBJDIR)/*.o *~ core $(INCLDIR)/*~
	
# SLUTT PAA FIL - Makefile
