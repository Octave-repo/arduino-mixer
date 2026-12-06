CC = gcc
CFLAGS = -Wall -Wextra -g -MMD -MP
TARGET = mixer.out
CFLAGS += -Iheaders

SRC = main.c $(wildcard lib/*.c)
OBJ = $(SRC:.c=.o)
DEP = $(OBJ:.o=.d)


all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $@ $(LDLIBS)

%.o: %.CC
	$(CC) $(CFLAGS) -c $< -o $@

-include $(DEP)

clean:
	rm -rf $(OBJ) $(DEP) $(TARGET)

rebuild: clean all

.PHONY: all clean rebuild