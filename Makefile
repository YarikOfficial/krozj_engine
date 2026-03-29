COMPILER = gcc
FLAGS = -lSDL3 -O3
FLAGS_DEBUG = -lSDL3 -Wall -g

TARGET = krozj_engine

SRCS = main.c
OBJS = $(SRCS:.c=.o)

.PHONY: clean run all

all: $(TARGET) run

$(TARGET): $(OBJS)
	$(COMPILER) $(FLAGS) -o $(TARGET) $(OBJS)

%.o: %.c
	$(COMPILER) $(FLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET) $(OBJS)