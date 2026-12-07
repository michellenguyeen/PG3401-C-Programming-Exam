# Task 4 - Makefile

# henviser til include-mappe
INCLDIR = ./include
CC = gcc
CFLAGS = -O2
CFLAGS += -I$(INCLDIR) -std=c89 -Wall

# henviser til obj-mappe
OBJDIR = obj

# henviser til en fil.h som maa finnes i include-mappe
# kan ogsaa slette fil.h og la staa tom hvis du ikke trenger filen naa
_DEPS = task4_prime.h
DEPS = $(patsubst %,$(INCLDIR)/%,$(_DEPS))

# endre paa fil.o til filnavnet som skal kompileres
_OBJS = task4_threads.o task4_prime.o
OBJS = $(patsubst %,$(OBJDIR)/%,$(_OBJS))

$(OBJDIR)/%.o: %.c $(DEPS)
	$(CC) -c -o $@ $< $(CFLAGS)
	
# maa bytte ut fil med filnavnet til kompilert fil
# deretter kjøre etterpaa med ./fil
# Lagt inn -lpthread som linker inn pthread biblioteket (POSIX threads)
task4_threads: $(OBJS)
	gcc -o $@ $^ $(CFLAGS) -lpthread
	
.PHONY: clean

clean:
	rm -f $(OBJDIR)/*.o *~ core $(INCLDIR)/*~
	
# SLUTT PAA FIL - Makefile
