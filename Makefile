### ПАРАМЕТРЫ ###
# Опции
DEBUG ?= 0
TRACY ?= 0
TRACY_PATH = external/tracy/profiler/build/tracy-profiler

# Компиляторы
CC = gcc
CXX = g++

# Флаги сборки (Проверка хедеров)
CFLAGS += -Iinclude -MMD -MP 	
CXXFLAGS += -MMD -MP
CXXFLAGS += -Iexternal/imgui -Iexternal/imgui/backends 	# ImGui
ifeq ($(DEBUG),1)	# DEBUG
	CFLAGS += -Wall -ggdb -O0
	CXXFLAGS += -Wall -ggdb -O0
else
	CFLAGS += -O3
	CXXFLAGS += -O3
endif
ifeq ($(TRACY),1)	# TRACY
	CFLAGS += -Iexternal/tracy/public -DTRACY_ENABLE
	CXXFLAGS += -Iexternal/tracy/public -DTRACY_ENABLE
endif
# Флаги линковки	OpenGL DynamicLoader GLFW Math
LDFLAGS = -lGL -ldl -lglfw -lm

# Исходные файлы
SRC_C = src/collision.c			\
		src/entity.c			\
		src/gl.c				\
		src/glfw_callbacks.c	\
		src/kengine.c			\
		src/render.c			\
		src/scene.c				\
		src/window.c			\
		src/test.c				
SRC_CXX = external/imgui/imgui.cpp 						\
		external/imgui/imgui_widgets.cpp 				\
		external/imgui/imgui_tables.cpp 				\
		external/imgui/imgui_draw.cpp 					\
		external/imgui/backends/imgui_impl_opengl3.cpp 	\
		external/imgui/backends/imgui_impl_glfw.cpp 
	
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
TARGET = kengine

### СБОРКА ###
# Цели игнорируют файлы
.PHONY: all run clean clean_all debug tracy

# Стандартный контроль
all: $(TARGET) 		# Проверка
run: $(TARGET) 		# Запуск
	@echo [Makefile] Debug Enabled: $(DEBUG)
	@echo [Makefile] Tracy Enabled: $(TRACY)
	./$(TARGET)
clean:				# Очистка
	rm -rf build/src/ $(TARGET)
clean_all:			# Очистка
	rm -rf build/ $(TARGET)
debug:
	$(MAKE) DEBUG=1
tracy:
	$(MAKE) TRACY=1
	$(TRACY_PATH) &
	./$(TARGET)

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
