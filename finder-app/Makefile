# Default compiler configuration 
CC = $(CROSS_COMPILE)gcc
CFLAGS = -Wall -Werror

#Targets
TARGET = writer
OBJS = writer.o

# Default target: Builds the binary
all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)
%.O: %.c
	$(CC) $(CFLAGS) -c $< -o $@

#Clean target: Removes binaries and object files
clean:
	rm -f $(TARGET) $(OBJS)

.PHONY: all clean

