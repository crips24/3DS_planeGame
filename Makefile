NAME = PlaneGame
LIBPATH = lib/libmy.a
CC = clang
FLAGS =  -Wall -Wextra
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
	rm -rf release
	make -C lib/my fclean

re: fclean all

r: clean all

dbg : FLAGS =  -Wall -Wextra -g -fsanitize=address
dbg: r

release: all
	mkdir -p release/lib
	cp -r assets release/
	cp $(NAME) release/
	for lib in $$(ldd $(NAME) | grep '=> /' | grep -o '/[^ ]*'); do \
		cp -L "$$lib" release/lib/ ; \
	done
	echo "LD_LIBRARY_PATH=./lib ./PlaneGame" > release/start.sh
	chmod +x release/start.sh
