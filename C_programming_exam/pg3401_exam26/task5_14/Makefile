# Makefile - Oppgave 5

# henviser til include-mappe
INCLDIR = ./include
CC = gcc
CFLAGS = -O2
CFLAGS += -I$(INCLDIR) -std=c89 -Wall

# henviser til obj-mappe
OBJDIR = obj

# henviser til en fil.h som må finnes i include-mappe
# kan også slette fil.h og la stå tom hvis du ikke trenger filen nå
_DEPS = ewpdef.h server.h protocol.h
DEPS = $(patsubst %,$(INCLDIR)/%,$(_DEPS))

# endre på fil.o til filnavnet som skal kompileres
_OBJS = task5.o server.o protocol.o
OBJS = $(patsubst %,$(OBJDIR)/%,$(_OBJS))

$(OBJDIR)/%.o: %.c $(DEPS)
	$(CC) -c -o $@ $< $(CFLAGS)
	
# må bytte ut "hello" med filnavnet til kompilert fil
# deretter kjøre etterpå med ./fil
task5: $(OBJS)
	gcc -o $@ $^ $(CFLAGS)
	
.PHONY: clean

clean:
	rm -f $(OBJDIR)/*.o *~ core $(INCLDIR)/*~
	
# SLUTT PAA FIL - Makefile
