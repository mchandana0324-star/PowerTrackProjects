CC = gcc
CFLAGS = -Wall -Wextra -g

TARGET = text_editor

SOURCES = main.c text_ops.c cursor_navigation.c deleteWithoutUndo.c insertWithoutUndo.c stack.c display.c
OBJECTS = $(SOURCES:.c=.o)

$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJECTS)

%.o: %.c text_editor.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(TARGET)