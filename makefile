CFLAGS = -zI -I./include -I$(SDK) -I$(NAIMEN)/libc/include

# Directories
SRC_ROOT = source
OBJ_ROOT = obj

C_SRCS = $(SRC_ROOT)/eui_evnt.c $(SRC_ROOT)/eui_akai.c $(SRC_ROOT)/eui_widg.c $(SRC_ROOT)/eui.c

OBJS =  $(C_SRCS:$(SRC_ROOT)/%.c=$(OBJ_ROOT)/%.o) \
		$(S_SRCS:$(SRC_ROOT)/%.s=$(OBJ_ROOT)/%.o)

LIB = libeui.a

all: $(LIB) 

$(LIB): $(OBJS)
	$(AR) -rs $@ $(OBJS)

# Rule for C files (automatically creates subdirs in obj/)
$(OBJ_ROOT)/%.o: $(SRC_ROOT)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c -o $@ $<


clean: 
	rm -rf $(OBJ_ROOT) $(OBJ_MINI) $(LIB) $(MINI)

.PHONY: all clean
