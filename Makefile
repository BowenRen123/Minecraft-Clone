CXX = g++
TARGET = bin/main.exe
OBJ_DIR = bin/obj

SRC_CPP = $(wildcard src/*.cpp)
IMGUI_SRC = \
	include/imgui/imgui.cpp \
	include/imgui/imgui_draw.cpp \
	include/imgui/imgui_tables.cpp \
	include/imgui/imgui_widgets.cpp \
	include/imgui/imgui_impl_glfw.cpp \
	include/imgui/imgui_impl_opengl3.cpp
OBJ = $(patsubst src/%.cpp,$(OBJ_DIR)/%.o,$(SRC_CPP)) \
	  $(patsubst include/imgui/%.cpp,$(OBJ_DIR)/imgui_%.o,$(IMGUI_SRC)) \
	  $(OBJ_DIR)/glad.o

INCLUDE = -I"C:/Users/bowen/OneDrive/Documenti/New_folder/SDL 1/x86_64-w64-mingw32/include" \
	  -Iinclude \
	  -I"C:/Users/bowen/Downloads/glad/include" \
	  -Iinclude/game

CXXFLAGS = $(INCLUDE) -O2 -g -Wno-write-strings
LDFLAGS = -L"C:/Users/bowen/OneDrive/Documenti/New_folder/SDL 1/x86_64-w64-mingw32/lib" \
	  -Lbin \
	  -lmingw32 -lSDL2main -lSDL2 -lSDL2_image -lSDL2_ttf -lglfw3 -lopengl32 -lgdi32 \
	  "C:/Users/bowen/OneDrive/Documenti/New_folder/MinecraftClone/bin/OpenAL32.lib"

.PHONY: all clean
all: $(TARGET)

$(TARGET): $(OBJ) | bin
	$(CXX) $(OBJ) -o $@ $(LDFLAGS)

$(OBJ_DIR)/%.o: src/%.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -MMD -MP -MF "$(@:.o=.d)" -c "$<" -o "$@"

$(OBJ_DIR)/imgui_%.o: include/imgui/%.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -MMD -MP -MF "$(@:.o=.d)" -c "$<" -o "$@"

$(OBJ_DIR)/glad.o: src/glad.c | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -MMD -MP -MF "$(@:.o=.d)" -c "$<" -o "$@"

$(OBJ_DIR):
	if not exist "$(OBJ_DIR)" mkdir "$(OBJ_DIR)"

bin:
	if not exist "bin" mkdir "bin"

clean:
	powershell -NoProfile -Command "Remove-Item -LiteralPath 'bin/obj' -Recurse -Force -ErrorAction SilentlyContinue; Remove-Item -LiteralPath 'bin/main.exe' -Force -ErrorAction SilentlyContinue"

-include $(OBJ:.o=.d)

SHELL = cmd.exe
