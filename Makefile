ASM = $(wildcard *.s)
OBJ_DIR = obj
OBJ = $(addprefix $(OBJ_DIR)/, $(ASM:.s=.o))
NAME = $(OBJ_DIR)/libasm.a

all: clean build run

build: $(OBJ_DIR) $(OBJ) c

$(OBJ_DIR):
	@ mkdir -p $(OBJ_DIR)

$(OBJ_DIR)/%.o: %.s
	@nasm -f elf64 -g $< -o $@

run:
	@ ./tester

c: compile
compile:
	@ ar rcs $(NAME) $(OBJ)
	@ gcc tester.c $(NAME) -o tester

cc: clean
clean:
	@ rm -rf $(OBJ_DIR) tester

.PHONY: all build run ca compile_asm c compile clean_after clean