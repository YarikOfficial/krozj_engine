# Чиним цель
.DEFAULT_GOAL := all

### ПАРАМЕТРЫ ###
# Опции
DEBUG ?= 0
TRACY ?= 0
ASAN  ?= 0
TRACY_PATH 	 ?= external/tracy/profiler/build/tracy-profiler
ASAN_OPTIONS ?= log_path=asan.log

# Компиляторы
CC = gcc
CXX = g++

# Флаги сборки (Проверка хедеров)
CFLAGS += -Iinclude -MMD -MP
CXXFLAGS += -Iinclude -MMD -MP
CXXFLAGS += -Iexternal/imgui -Iexternal/imgui/backends 	# ImGui
# Флаги линковки	OpenGL DynamicLoader GLFW Math
LDFLAGS = -lGL -ldl -lglfw -lm
# Условные флаги
ifeq ($(DEBUG),1)	# DEBUG
	CFLAGS += -Wall -ggdb -O0
	CXXFLAGS += -Wall -ggdb -O0
else
	CFLAGS += -O3
	CXXFLAGS += -O3
endif
ifeq ($(ASAN),1)	# ASAN + LSAN
	CFLAGS += -fsanitize=address -fno-omit-frame-pointer -g
	CXXFLAGS += -fsanitize=address -fno-omit-frame-pointer -g
	LDFLAGS += -fsanitize=address
endif
ifeq ($(TRACY),1)	# TRACY
	CFLAGS += -Iexternal/tracy/public -DTRACY_ENABLE
	CXXFLAGS += -Iexternal/tracy/public -DTRACY_ENABLE
endif

# Исходные файлы
SRC_C += src/kengine/collision.c
SRC_C += src/kengine/entity.c
SRC_C += src/kengine/glfw_callbacks.c
SRC_C += src/kengine/kengine.c
SRC_C += src/kengine/renderer.c
SRC_C += src/kengine/scene.c
SRC_C += src/kengine/window.c
SRC_C += src/glad/gl.c
SRC_C += sandbox/gravity_grid.c

SRC_CXX += external/imgui/imgui.cpp
SRC_CXX += external/imgui/imgui_widgets.cpp
SRC_CXX += external/imgui/imgui_tables.cpp
SRC_CXX += external/imgui/imgui_draw.cpp
SRC_CXX += external/imgui/backends/imgui_impl_opengl3.cpp
SRC_CXX += external/imgui/backends/imgui_impl_glfw.cpp
SRC_CXX += src/imgui/imgui_layer.cpp

ifeq ($(TRACY),1)
	SRC_CXX += external/tracy/public/TracyClient.cpp
endif

# Объекты
OBJ_C = $(SRC_C:%.c=build/%.o)
OBJ_CXX = $(SRC_CXX:%.cpp=build/%.o)
OBJ = $(OBJ_C) $(OBJ_CXX)

# Зависимости заголовков
-include $(OBJ:.o=.d)

# Цель
TARGET = build/kengine

### СБОРКА ###
# Цели игнорируют файлы
.PHONY: all run clean clean_all debug tracy asan

# Стандартный контроль
all: $(TARGET) 		# Проверка
run: $(TARGET) 		# Запуск
	./$(TARGET)
clean:				# Очистка
	rm -rf build/ $(TARGET)
debug:
	$(MAKE) DEBUG=1
tracy:
	$(MAKE) TRACY=1
	$(TRACY_PATH) &
	./$(TARGET)
asan:
	$(MAKE) DEBUG=1 ASAN=1

# Линковка
$(TARGET): $(OBJ)
	$(CXX) $(LDFLAGS) $^ -o $@

# Компиляция
build/%.o: %.c		# Файлы проекта
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@
build/%.o: %.cpp	# Файлы сабмодулей
	mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@
