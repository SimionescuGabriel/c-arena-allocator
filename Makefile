CC      := gcc
CFLAGS  := -Wall -Wextra -std=c17 -g -fsanitize=address -MMD -MP
LDFLAGS := -fsanitize=address

TARGET  := test_arena
SRCS    := main.c arena.c
OBJS    := $(SRCS:.c=.o)
DEPS    := $(OBJS:.o=.d)

# Default rule when you run `make`
all: $(TARGET)

# Step 2: Link object files into the final executable
$(TARGET): $(OBJS)
	$(CC) $(LDFLAGS) $(OBJS) -o $(TARGET)

# Step 1: Compile each .c file into a .o object file
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Include auto-generated header dependencies
-include $(DEPS)

# Remove build artifacts
clean:
	rm -f $(OBJS) $(DEPS) $(TARGET)

.PHONY: all clean
