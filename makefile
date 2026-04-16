# Global name
TARGET = L
STATIC_LIB = liblinkedlist.a
DYNAMIC_LIB = liblinkedlist.so

# Compilator
CXX = g++
AR = ar

# Options
CXXFLAGS = -Wall -Wextra -std=c++20 -O2 -MMD -MP
CXXFLAGS_SHARED = $(CXXFLAGS) -fPIC
ARFLAGS = rcs
LDLIBS = 

# Repositories
DEP_DIR = dependencies
OBJ_DIR = $(DEP_DIR)/o
DEP_SUBDIR = $(DEP_DIR)/d
INC_DIR = include

# Files
SRC = $(wildcard *.cpp)
OBJ = $(patsubst %.cpp,$(OBJ_DIR)/%.o,$(SRC))
DEP = $(patsubst %.cpp,$(DEP_SUBDIR)/%.d,$(SRC))

# Principals targets
all: $(TARGET)

$(TARGET): $(OBJ)
	@$(CXX) -o $@ $^ $(LDLIBS)

libs: CXXFLAGS := $(CXXFLAGS)
libs: $(STATIC_LIB)

libd: CXXFLAGS := $(CXXFLAGS_SHARED)
libd: $(DYNAMIC_LIB)


# Static lib
$(STATIC_LIB): $(OBJ)
	@$(AR) $(ARFLAGS) $@ $^


# Dynamic lib
$(DYNAMIC_LIB): $(OBJ)
	@$(CXX) -shared -o $@ $^


# Objects compilation
$(OBJ_DIR)/%.o: %.cpp | $(OBJ_DIR) $(DEP_SUBDIR)
	@$(CXX) $(CXXFLAGS) -I$(INC_DIR) -c $< -o $@
	@mv $(basename $@).d $(DEP_SUBDIR)/ 2>/dev/null || true

# Directories
$(OBJ_DIR):
	@mkdir -p $(OBJ_DIR)

$(DEP_SUBDIR):
	@mkdir -p $(DEP_SUBDIR)

# Automatic dependencies
-include $(DEP)

# Cleaning
clean:
	@rm -rf $(DEP_DIR) $(TARGET) $(STATIC_LIB) $(DYNAMIC_LIB)

distclean: clean
