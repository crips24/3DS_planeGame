NAME = PlaneGame
LIBPATH = lib/libmy.a
CC = clang
FLAGS =  -Wall -Wextra
LIBS = -Llib -lmy -lm -lcsfml-graphics -lcsfml-window -lcsfml-system
INCLUDE = -Iinclude
OBJ_DIR = obj

WIN_CC ?= x86_64-w64-mingw32-gcc
WIN_AR ?= x86_64-w64-mingw32-ar
WIN_CSFML ?= ./lib/CSFML
WIN_SFML ?= ./lib/SFML
WIN_NAME = PlaneGame.exe
WIN_OBJ_DIR = obj_win
WIN_LIBPATH = lib/win/libmy.a
WIN_FLAGS = -Wall -Wextra -D_GNU_SOURCE
WIN_INCLUDE = -Iinclude -I$(WIN_CSFML)/include
WIN_LIBS = -Llib/win -L$(WIN_CSFML)/lib/gcc -lmy -lcsfml-graphics -lcsfml-window -lcsfml-system
WIN_RUNTIME_DLLS = libgcc_s_seh-1.dll libwinpthread-1.dll libstdc++-6.dll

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
WIN_OBJ = $(SRC:src/%.c=$(WIN_OBJ_DIR)/%.o)

all: $(NAME) 
$(NAME) : $(LIBPATH) $(OBJ)
	$(CC) -o $(NAME) $(OBJ) $(LIBS) $(FLAGS) $(INCLUDE)

$(LIBPATH):
	make -C lib/my

$(OBJ_DIR)/%.o: src/%.c
	@mkdir -p $(dir $@)
	$(CC) -c $< -o $@ $(FLAGS) $(INCLUDE)

$(WIN_LIBPATH):
	mkdir -p lib/win
	make -C lib/my fclean
	make -C lib/my CC=$(WIN_CC) AR=$(WIN_AR) all
	cp lib/libmy.a $(WIN_LIBPATH)
	make -C lib/my clean
	rm -f lib/libmy.a lib/my/libmy.a


$(WIN_OBJ_DIR)/%.o: src/%.c
	@mkdir -p $(dir $@)
	$(WIN_CC) -c $< -o $@ $(WIN_FLAGS) $(WIN_INCLUDE)

$(WIN_NAME): $(WIN_LIBPATH) $(WIN_OBJ)
	$(WIN_CC) -o $@ $(WIN_OBJ) $(WIN_LIBS) $(WIN_FLAGS)

windows_release: $(WIN_NAME)
	rm -rf release_win
	mkdir -p release_win
	cp $(WIN_NAME) release_win/
	cp -r assets release_win/
	cp $(WIN_CSFML)/bin/*.dll release_win/
	cp $(WIN_SFML)/bin/*.dll release_win/
	for dll in $(WIN_RUNTIME_DLLS); do \
		cp "$$($(WIN_CC) -print-file-name=$$dll)" release_win/ ; \
	done

clean:
	rm -rf $(OBJ_DIR)
	rm -rf $(WIN_OBJ_DIR)
	rm -f *.gcda *.gcno
	rm -f vgcore.*
fclean: clean
	rm -f $(NAME)
	rm -f $(WIN_NAME)
	rm -rf lib/win
	rm -rf tests/build
	rm -f tests/unit_tests
	rm -rf release
	rm -rf release_win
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

.PHONY: windows_release
