COMPILER = gcc
CC  = gcc
CXX = g++

CFLAGS = -Iinclude -Iexternal/tracy/public -O3 -Wall -ggdb -DTRACY_ENABLE
LDFLAGS = -Llib -lGL -ldl -lglfw -lm

TARGET = krozj_engine
TRACY = external/tracy/profiler/build/tracy-profiler

SRCF = src/
LIBF = lib/
BUILDF = .build/

SRCS = $(SRCF)test.c $(SRCF)kengine.c $(SRCF)window.c \
	   $(SRCF)render.c  $(SRCF)scene.c $(SRCF)collision.c \
	   $(SRCF)entity.c $(SRCF)glfw_callbacks.c $(SRCF)gl.c
OBJS = $(patsubst $(SRCF)%.c,$(BUILDF)%.o,$(SRCS))
TRACY_OBJ = .build/TracyClient.o

.PHONY: clean run all

all: $(TARGET) run

# $(TARGET): $(OBJS)
# 	$(COMPILER) $^ -o $@ $(LDFLAGS)

$(TARGET): $(OBJS) $(TRACY_OBJ)
	$(CXX) $^ -o $@ $(LDFLAGS)

$(BUILDF)%.o: $(SRCF)%.c
	@mkdir -p $(BUILDF)
	$(COMPILER) $(CFLAGS) -c $< -o $@

$(BUILDF)%.o: $(LIBF)%.c
	@mkdir -p $(BUILDF)
	$(COMPILER) $(CFLAGS) -c $< -o $@

$(TRACY_OBJ): external/tracy/public/TracyClient.cpp
	@mkdir -p .build
	$(CXX) $(CFLAGS) -DTRACY_ENABLE -c $< -o $@

tracy: $(TARGET)
	$(TRACY) &
	./$(TARGET)

clean:
	rm -rf $(BUILDF) $(TARGET)