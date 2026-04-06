COMPILER = gcc

CFLAGS = -O3 -Wall -Isrc
LDFLAGS = -lSDL3 -lGL

TARGET = krozj_engine

SRCF = src/
BUILDF = .build/

SRCS = $(SRCF)test.c $(SRCF)window.c $(SRCF)render.c $(SRCF)kengine.c
OBJS = $(patsubst $(SRCF)%.c,$(BUILDF)%.o,$(SRCS))

.PHONY: clean run all

all: $(TARGET) run

$(TARGET): $(OBJS)
	$(COMPILER) $^ -o $@ $(LDFLAGS)

$(BUILDF)%.o: $(SRCF)%.c
	@mkdir -p $(BUILDF)
	$(COMPILER) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf $(BUILDF) $(TARGET)