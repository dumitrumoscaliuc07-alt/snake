CXX ?= g++
AR ?= ar
CPPFLAGS ?= -Ithird_party/nlohmann_json/include
CXXFLAGS ?= -std=c++17 -Wall -Wextra -pedantic

OBJ_DIR = build/obj
LIB_DIR = build/lib
JSON_HEADER = third_party/nlohmann_json/include/nlohmann/json.hpp
JSON_URL = https://raw.githubusercontent.com/nlohmann/json/v3.12.0/single_include/nlohmann/json.hpp
APP_OBJECTS = $(OBJ_DIR)/direction.o $(OBJ_DIR)/game_engine.o $(OBJ_DIR)/painter.o $(OBJ_DIR)/main.o
DATA_LIBS = $(LIB_DIR)/libscore_storage.a $(LIB_DIR)/libsnake.a $(LIB_DIR)/libapple.a $(LIB_DIR)/libboard.a $(LIB_DIR)/libpoint.a

.PHONY: all clean SnakeGame

all: SnakeGame

SnakeGame: Snake.exe

Snake.exe: $(APP_OBJECTS) $(DATA_LIBS)
	$(CXX) $(CXXFLAGS) -o $@ $(APP_OBJECTS) $(DATA_LIBS)

$(OBJ_DIR):
ifeq ($(OS),Windows_NT)
	if not exist "$@" mkdir "$@"
else
	mkdir -p $@
endif

$(LIB_DIR):
ifeq ($(OS),Windows_NT)
	if not exist "$@" mkdir "$@"
else
	mkdir -p $@
endif

$(JSON_HEADER):
ifeq ($(OS),Windows_NT)
	if not exist "$(dir $@)" mkdir "$(dir $@)"
else
	mkdir -p $(dir $@)
endif
	curl -L --fail --silent --show-error --output $@ $(JSON_URL)

$(OBJ_DIR)/score_storage.o: $(JSON_HEADER)

$(OBJ_DIR)/%.o: %.cpp | $(OBJ_DIR)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -I. -c $< -o $@

$(LIB_DIR)/lib%.a: $(OBJ_DIR)/%.o | $(LIB_DIR)
	$(AR) rcs $@ $<

clean:
ifeq ($(OS),Windows_NT)
	if exist build rmdir /s /q build
	if exist Snake.exe del /q Snake.exe
else
	rm -rf build Snake.exe
endif
