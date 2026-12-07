# MAKEFILE - Oppgave 6

# henviser til include-mappe
INCLDIR = ./include
CC = gcc
CFLAGS = -O2
CFLAGS += -I$(INCLDIR) -std=c89 -Wall

# henviser til obj-mappe
OBJDIR = obj

# henviser til en fil.h som maa finnes i include-mappe
# kan ogsaa slette fil.h og la staa tom hvis du ikke trenger filen naa
_DEPS = client.h protocol.h ewpdef.h
DEPS = $(patsubst %,$(INCLDIR)/%,$(_DEPS))

# endre paa fil.o til filnavnet som skal kompileres
_OBJS = task6.o client.o protocol.o
OBJS = $(patsubst %,$(OBJDIR)/%,$(_OBJS))

$(OBJDIR)/%.o: %.c $(DEPS)
	$(CC) -c -o $@ $< $(CFLAGS)
	
# maa bytte ut fil med filnavnet til kompilert fil
# deretter kjore etterpå med ./fil
task6: $(OBJS)
	gcc -o $@ $^ $(CFLAGS)
	
.PHONY: clean

clean:
	rm -f $(OBJDIR)/*.o *~ core $(INCLDIR)/*~

# SLUTT PAA FIL - Makefile
