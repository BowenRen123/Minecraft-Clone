
SHELL = cmd.exe
MAKEFLAGS += -j$(NUMBER_OF_PROCESSORS)

CXX = g++
TARGET = bin/main.exe
OBJ_DIR = bin/obj

SRC_CPP = $(wildcard src/*.cpp src/*/*.cpp src/*/*/*.cpp)
CPP_OBJ = $(addprefix $(OBJ_DIR)/,$(notdir $(SRC_CPP:.cpp=.o)))
vpath %.cpp $(sort $(dir $(SRC_CPP)))

IMGUI_SRC = \
	include/imgui/imgui.cpp \
	include/imgui/imgui_draw.cpp \
	include/imgui/imgui_tables.cpp \
	include/imgui/imgui_widgets.cpp \
	include/imgui/imgui_impl_glfw.cpp \
	include/imgui/imgui_impl_opengl3.cpp

OBJ = $(CPP_OBJ) \
	  $(patsubst include/imgui/%.cpp,$(OBJ_DIR)/imgui_%.o,$(IMGUI_SRC)) \
	  $(OBJ_DIR)/glad.o

INCLUDE = -I"C:/Users/bowen/OneDrive/Documenti/New_folder/SDL 1/x86_64-w64-mingw32/include" \
	  -Isrc \
	  -Iinclude \
	  -I"C:/Users/bowen/Downloads/glad/include" \
	  -Iinclude/game

# Fast O1 release build
OPTFLAGS ?= -O1 -DNDEBUG
STRIP_FLAG ?= -s

CXXFLAGS = $(INCLUDE) $(OPTFLAGS) -Wno-write-strings
LDFLAGS = $(OPTFLAGS) $(STRIP_FLAG) \
	  -L"C:/Users/bowen/OneDrive/Documenti/New_folder/SDL 1/x86_64-w64-mingw32/lib" \
	  -Lbin \
	  -lmingw32 -lSDL2main -lSDL2 -lSDL2_image -lSDL2_ttf -lglfw3 -lopengl32 -lgdi32 \
	  "C:/Users/bowen/OneDrive/Documenti/New_folder/MinecraftClone/bin/OpenAL32.lib"

.PHONY: all clean debug pgo-gen pgo-use pgo-clean

all: $(TARGET)

debug:
	$(MAKE) clean
	$(MAKE) all OPTFLAGS="-O0 -g -DDEBUG" STRIP_FLAG=""

pgo-gen:
	$(MAKE) clean
	$(MAKE) all OPTFLAGS="-O1 -DNDEBUG -fprofile-generate=bin/pgo"

pgo-use:
	$(MAKE) clean
	$(MAKE) all OPTFLAGS="-O1 -DNDEBUG -fprofile-use=bin/pgo -fprofile-correction"

pgo-clean:
	powershell -NoProfile -Command "Remove-Item -LiteralPath 'bin/pgo' -Recurse -Force -ErrorAction SilentlyContinue"

$(TARGET): $(OBJ) | bin
	$(CXX) $(OBJ) -o $@ $(LDFLAGS)

$(OBJ_DIR)/%.o: %.cpp | $(OBJ_DIR)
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
