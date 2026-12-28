CC        ?= gcc
STD       := -std=c11
WARN      := -Wall -Wextra -Wshadow -Wimplicit-function-declaration -Wincompatible-pointer-types
SRC_DIR   := src
INC_DIRS  := -I$(SRC_DIR) -Ithird_party
CPPFLAGS  := $(INC_DIRS) -MMD -MP
CFLAGS    := $(STD) $(WARN) -O2 -g
LDFLAGS   :=
LDLIBS    := -lpthread -lm -ldl

TARGET    := app
SRCS      := main.c components.c display.c instructions.c keyboard.c stack.c timers.c audio.c
BUILD_DIR := build
OBJS      := $(SRCS:%.c=$(BUILD_DIR)/%.o)
DEPS      := $(OBJS:.o=.d)

.PHONY: all debug asan tsan clean distclean

all: $(TARGET)

debug: CFLAGS := $(STD) $(WARN) -O0 -g3
debug: $(TARGET)

asan: CFLAGS := $(STD) $(WARN) -O1 -g3 -fsanitize=address,undefined -fno-omit-frame-pointer
asan: LDFLAGS += -fsanitize=address,undefined
asan: $(TARGET)

tsan: CFLAGS := $(STD) $(WARN) -O1 -g3 -fsanitize=thread -fno-omit-frame-pointer
tsan: LDFLAGS += -fsanitize=thread
tsan: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(LDFLAGS) -o $@ $(OBJS) $(LDLIBS)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(BUILD_DIR) $(TARGET)

distclean: clean
	rm -f dump

-include $(DEPS)