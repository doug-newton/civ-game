TARGET_EXEC := civ_game
SRC_DIR := ./src
BUILD_DIR := ./build

CXXFLAGS += -g
LDFLAGS += -g

LDFLAGS += -ldl -lglfw

SRC := $(shell find $(SRC_DIR) -name '*.cpp' -or -name '*.c')
OBJ := $(SRC:%=$(BUILD_DIR)/%.o)
DEP := $(OBJ:%.o=%.d)

HDR_DIRS := $(shell find $(SRC_DIR) -type d)
INC_FLAGS := $(addprefix -I,$(HDR_DIRS))

CPPFLAGS := $(INC_FLAGS) -MMD -MP

$(BUILD_DIR)/$(TARGET_EXEC): $(OBJ)
	$(CXX) $(OBJ) -o $@ $(LDFLAGS)

$(BUILD_DIR)/%.c.o: %.c
	mkdir -p $(dir $@)
	$(CC) $(CPPFLAGS) $(CCFLAGS) -c $< -o $@

$(BUILD_DIR)/%.cpp.o: %.cpp
	mkdir -p $(dir $@)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

.PHONY: clean run
clean:
	rm -rf $(BUILD_DIR)

run: $(BUILD_DIR)/$(TARGET_EXEC)
	./$(BUILD_DIR)/$(TARGET_EXEC)

-include $(DEP)
