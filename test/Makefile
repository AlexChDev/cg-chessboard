# Variabili
CXX = g++
CXXFLAGS = -Wall -std=c++17 -fPIC

ENGINE_PATH = ../engine
ENGINE_INCLUDE = -I$(ENGINE_PATH)
PATHLIB_DEBUG = ../engine/bin/Debug
PATHLIB_RELEASE = ../engine/bin/Release

ENGINE_LIBRARY_DEBUG = $(PATHLIB_DEBUG)/libengine.so
ENGINE_LIBRARY_RELEASE = $(PATHLIB_RELEASE)/libengine.so

ENGINE_LIBDIR_PATH_DEBUG = $(ENGINE_PATH)/bin/Debug
ENGINE_LIBDIR_PATH_RELEASE = $(ENGINE_PATH)/bin/Release

ENGINE_LIB_PATH_DEBUG = $(ENGINE_LIBDIR_PATH_DEBUG)/libengine.so
ENGINE_LIB_PATH_RELEASE = $(ENGINE_LIBDIR_PATH_RELEASE)/libengine.so

LDFLAGS_DEBUG = -L$(ENGINE_LIBDIR_PATH_DEBUG)
LDFLAGS_RELEASE = -L$(ENGINE_LIBDIR_PATH_RELEASE)

LIBS = -lengine

SRC = $(wildcard *.cpp)  # Prende tutti i file .cpp nella cartella test
OBJ = $(SRC:.cpp=.o)

TARGET_DEBUG = bin/Debug/test
TARGET_RELEASE = bin/Release/test

.PHONY = all clean
# Regole
all: $(TARGET_DEBUG) $(TARGET_RELEASE)

$(TARGET_DEBUG): $(OBJ)
	@mkdir -p bin/Debug
	$(CXX) -o $@ $^ $(ENGINE_INCLUDE) $(LDFLAGS_DEBUG) $(ENGINE_LIBRARY_DEBUG) $(LIBS)

$(TARGET_RELEASE): $(OBJ)
	@mkdir -p bin/Release
	$(CXX) -o $@ $^ $(ENGINE_INCLUDE) $(LDFLAGS_RELEASE) $(ENGINE_LIBRARY_RELEASE) $(LIBS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $< $(ENGINE_INCLUDE)

clean:
	rm -rf $(OBJ) $(TARGET_DEBUG) $(TARGET_RELEASE)