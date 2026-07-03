COMPILER = gcc

CFLAGS = -Iinclude -O3 -Wall -ggdb
LDFLAGS = -Llib -lGL -ldl -lglfw -lm

TARGET = krozj_engine

SRCF = src/
LIBF = lib/
BUILDF = .build/

SRCS = $(SRCF)test.c $(SRCF)kengine.c $(SRCF)window.c \
	   $(SRCF)render.c  $(SRCF)scene.c $(SRCF)collision.c \
	   $(SRCF)entity.c $(SRCF)glfw_callbacks.c $(SRCF)gl.c
OBJS = $(patsubst $(SRCF)%.c,$(BUILDF)%.o,$(SRCS))

.PHONY: clean run all

all: $(TARGET) run

$(TARGET): $(OBJS)
	$(COMPILER) $^ -o $@ $(LDFLAGS)

$(BUILDF)%.o: $(SRCF)%.c
	@mkdir -p $(BUILDF)
	$(COMPILER) $(CFLAGS) -c $< -o $@

$(BUILDF)%.o: $(LIBF)%.c
	@mkdir -p $(BUILDF)
	$(COMPILER) $(CFLAGS) -c $< -o $@

run: $(TA)
	./$(TARGET)

clean:
	rm -rf $(BUILDF) $(TARGET)