#
## EPITECH PROJECT, 2026
## myhunter
## File description:
## makefile
#

NAME = myhunter
LIBPATH = lib/libmy.a
CC = epiclang
FLAGS =  -Wall -Wextra -g -fsanitize=address
LIBS = -Llib -lmy -lm -lcsfml-graphics -lcsfml-window -lcsfml-system
INCLUDE = -Iinclude
OBJ_DIR = obj

SRC = 	src/main.c \
		src/setup.c \
		src/game.c \
		src/debug.c \
		src/dummies.c \
		src/hud.c \
		src/objects/player/player.c \
		src/objects/bullet/bullet.c \
		src/objects/cloud/cloud.c \
		src/objects/enemy/enemy.c \
		src/objects/smoke/smoke.c \
		src/objects/missile/missile.c \
		src/objects/bonuses/bonuses.c

OBJ = $(SRC:src/%.c=$(OBJ_DIR)/%.o)

all: $(NAME) 
$(NAME) : $(LIBPATH) $(OBJ)
	$(CC) -o $(NAME) $(OBJ) $(LIBS) $(FLAGS) $(INCLUDE)

$(LIBPATH):
	make -C lib/my

$(OBJ_DIR)/%.o: src/%.c
	@mkdir -p $(dir $@)
	$(CC) -c $< -o $@ $(FLAGS) $(INCLUDE)

clean:
	rm -rf $(OBJ_DIR)
	rm -f *.gcda *.gcno
	rm -f vgcore.*
fclean: clean
	rm -f $(NAME)
	rm -rf tests/build
	rm -f tests/unit_tests
	make -C lib/my fclean

re: fclean all

unit_tests: fclean $(NAME)
	mkdir -p tests/build
	clang -o tests/build/unit_tests $(TESTS) $(OBJ) $(INCLUDE) -lcriterion --coverage 
	mv ./tests/build/unit_tests ./tests/unit_tests

tests_run: FLAGS := --coverage
tests_run: unit_tests
	./tests/unit_tests
