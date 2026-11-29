##
### EPITECH PROJECT, 2026
### LIBMY
### File description:
### makefile for building the lib
##

NAME = libmy.a
CC = clang
AR ?= ar
INCLUDE = -Iinclude
FLAGS = -Wall -Wextra
SRC = ./src/checkUtils/my_isalpha.c \
./src/checkUtils/my_islower.c \
./src/checkUtils/my_isnum.c \
./src/checkUtils/my_is_prime.c \
./src/checkUtils/my_isprintable.c \
./src/checkUtils/my_isupper.c \
./src/checkUtils/my_str_isalpha.c \
./src/checkUtils/my_str_islower.c \
./src/checkUtils/my_str_isnum.c \
./src/checkUtils/my_str_isprintable.c \
./src/checkUtils/my_str_isupper.c \
./src/computeUtils/my_compute_power_rec.c \
./src/computeUtils/my_compute_square_root.c \
./src/computeUtils/my_getnbr_base.c \
./src/computeUtils/my_getnbr.c \
./src/computeUtils/my_numlen.c \
./src/putUtils/my_putchar.c \
./src/putUtils/my_putnbr_base.c \
./src/putUtils/my_putnbr.c \
./src/putUtils/my_putstr.c \
./src/putUtils/my_put_unsigned_base.c \
./src/putUtils/my_showstr.c \
./src/putUtils/my_show_word_array.c \
./src/strUtils/my_revstr.c \
./src/strUtils/my_strcapitalize.c \
./src/strUtils/my_strcat.c \
./src/strUtils/my_strcmp.c \
./src/strUtils/my_strcpy.c \
./src/strUtils/my_strlen.c \
./src/strUtils/my_strlowcase.c \
./src/strUtils/my_strncat.c \
./src/strUtils/my_strncmp.c \
./src/strUtils/my_strncpy.c \
./src/strUtils/my_strstr.c \
./src/strUtils/my_str_to_word_array.c \
./src/strUtils/my_strupcase.c \
./src/strUtils/my_strdup.c \
./src/printf/printf.c \
./src/printf/vprintf.c \
./src/printf/parser.c \
./src/printf/parser/flags.c \
./src/printf/parser/len_modi.c \
./src/printf/parser/precision.c \
./src/printf/parser/type.c \
./src/printf/parser/width.c \
./src/printf/display/display_block.c \
./src/printf/display/get_arg.c \
./src/printf/display/display_nbr.c \
./src/printf/display/display_text.c \
./src/printf/display/padding.c \
./src/printf/display/nbr_format.c \
./src/printf/display/float_utils.c \
./src/printf/display/display_float.c \
./src/printf/display/display_scientific.c \
./src/printf/display/display_g.c \
./src/printf/display/return_count.c \
./src/printf/display/display_hexfloat.c \
./src/printf/display/hexfloat_format.c \
./src/printf/display/hexfloat_print.c \
./src/listutils/free_list.c \
./src/listutils/list_utils.c \
./src/listutils/my_add_in_sorted_list.c \
./src/listutils/my_apply_on_matching_nodes.c \
./src/listutils/my_apply_on_nodes.c \
./src/listutils/my_concat_list.c \
./src/listutils/my_delete_nodes.c \
./src/listutils/my_find_node.c \
./src/listutils/my_list_size.c \
./src/listutils/my_merge.c \
./src/listutils/my_sort_list.c


TESTS = ./tests/test_my_printf.c \
./tests/test_parse.c \
./tests/test_strutils.c \
./tests/test_pututils.c \
./tests/test_display.c \
./tests/test_checkutils.c \
./tests/test_computeutils.c

OBJ_DIR = obj
OBJ = $(SRC:./src/%.c=$(OBJ_DIR)/%.o)

all: $(NAME)

$(NAME) : $(OBJ) $(LIBFILES)
	$(AR) rcs $(NAME) $(OBJ)
	cp $(NAME) ../
	cp -r include/* ../../include

$(OBJ_DIR)/%.o: ./src/%.c
	@mkdir -p $(dir $@)
	$(CC) -c $< -o $@ $(FLAGS) $(INCLUDE)

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(NAME)
	rm -rf tests/build
	rm -f tests/unit_tests
	rm -f ../$(NAME)
	rm -rf ../../include/libmy*

re: fclean all

unit_tests: fclean $(NAME)
	mkdir -p tests/build
	clang -o tests/build/unit_tests $(TESTS) $(OBJ) $(INCLUDE) -lcriterion --coverage 
	mv ./tests/build/unit_tests ./tests/unit_tests

tests_run: FLAGS := --coverage
tests_run: unit_tests
	./tests/unit_tests

test_main: all
	mkdir -p tests/build
	clang -Iinclude tests/main.c -L./ -lmy -o tests/build/build
	./tests/build/build

