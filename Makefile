CC = clang

# LIB_FLAGS = -L /opt/homebrew/Cellar/glfw/3.4/lib -lglfw -L /opt/homebrew/Cellar/cglm/0.9.6/lib -lcglm -framework OpenGL -framework Cocoa -framework IOKit
LIB_FLAGS = -L /opt/homebrew/lib -lglfw -lcglm -framework OpenGL -framework Cocoa -framework IOKit
# INC_FLAGS = -I /opt/homebrew/Cellar/glfw/3.4/include -I /opt/homebrew/Cellar/cglm/0.9.6/include
INC_FLAGS = -I /opt/homebrew/include
CCOM_FLAGS = -g -Wall -Wextra

C_FLAGS = $(LIB_FLAGS) $(INC_FLAGS) $(CCOM_FLAGS)

C_FILES = $(wildcard src/*.c)
H_FILES = $(wildcard src/*.h)


all: main

main: $(C_FILES) $(H_FILES)
	$(CC) $(C_FLAGS) $(C_FILES) -DGL_SILENCE_DEPRECATION -o $@


run:
	make
	./main
clean:
	rm main