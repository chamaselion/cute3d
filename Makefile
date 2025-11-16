# Cub3D - Modern C++ Makefile with SDL2

NAME = cub3D
CXX = g++
CXXFLAGS = -Wall -Wextra -Werror -std=c++11 -O2

# High-performance flags (used by 'perf' target)
PERF_FLAGS = -O3 -march=native -flto -DNDEBUG -fno-omit-frame-pointer -pipe

ifeq ($(ENABLE_FAST_MATH),1)
PERF_FLAGS += -ffast-math
endif
INCLUDES = -Iincludes
LIBS = -lSDL2 -lSDL2_image -lm

# Source directories
SRC_DIR = sources
OBJ_DIR = obj

# Source files
SRCS = $(SRC_DIR)/main.cpp \
       $(SRC_DIR)/Game.cpp \
       $(SRC_DIR)/Map.cpp \
       $(SRC_DIR)/Player.cpp \
       $(SRC_DIR)/Camera.cpp \
       $(SRC_DIR)/Renderer.cpp \
       $(SRC_DIR)/TextureManager.cpp \
       $(SRC_DIR)/InputHandler.cpp \
       $(SRC_DIR)/Logger.cpp \
       $(SRC_DIR)/Item.cpp \
       $(SRC_DIR)/ItemManager.cpp \
       $(SRC_DIR)/PlayerManager.cpp

# Object files
OBJS = $(SRCS:$(SRC_DIR)/%.cpp=$(OBJ_DIR)/%.o)

# Colors
RED = \033[0;31m
GREEN = \033[0;32m
YELLOW = \033[0;33m
BLUE = \033[0;34m
NC = \033[0m

all: $(NAME)
	@echo "$(GREEN)✓ Build complete!$(NC)"

# Performance build (aggressive optimizations)
perf: 
	@echo "$(BLUE)Starting performance build...$(NC)"
	@$(MAKE) fclean >/dev/null
	@$(MAKE) CXXFLAGS="$(filter-out -O2,$(CXXFLAGS)) $(PERF_FLAGS)" all
	@echo "$(GREEN)✓ Performance build complete!$(NC)"

$(NAME): $(OBJS)
	@echo "$(BLUE)Linking $(NAME)...$(NC)"
	@$(CXX) $(CXXFLAGS) $(OBJS) -o $(NAME) $(LIBS)
	@echo "$(GREEN)✓ $(NAME) created successfully!$(NC)"

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(OBJ_DIR)
	@echo "$(YELLOW)Compiling $<...$(NC)"
	@$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

clean:
	@echo "$(RED)Cleaning object files...$(NC)"
	@rm -rf $(OBJ_DIR)
	@echo "$(GREEN)✓ Clean complete$(NC)"

fclean: clean
	@echo "$(RED)Removing $(NAME)...$(NC)"
	@rm -f $(NAME)
	@echo "$(GREEN)✓ Full clean complete$(NC)"

re: fclean all

# Install SDL2 dependencies (Linux)
install-deps:
	@echo "$(BLUE)Installing SDL2 dependencies...$(NC)"
	@sudo apt-get update
	@sudo apt-get install -y libsdl2-dev libsdl2-image-dev
	@echo "$(GREEN)✓ Dependencies installed$(NC)"

# Check if SDL2 is installed
check-deps:
	@echo "$(BLUE)Checking SDL2 installation...$(NC)"
	@pkg-config --exists sdl2 && echo "$(GREEN)✓ SDL2 found$(NC)" || echo "$(RED)✗ SDL2 not found. Run 'make install-deps'$(NC)"
	@pkg-config --exists SDL2_image && echo "$(GREEN)✓ SDL2_image found$(NC)" || echo "$(RED)✗ SDL2_image not found. Run 'make install-deps'$(NC)"

run: $(NAME)
	@echo "$(BLUE)Running $(NAME)...$(NC)"
	@./$(NAME) maps/map.cub

help:
	@echo "$(BLUE)Cub3D - Modern C++ Build System$(NC)"
	@echo ""
	@echo "$(YELLOW)Targets:$(NC)"
	@echo "  all          - Build the project (default)"
	@echo "  clean        - Remove object files"
	@echo "  fclean       - Remove object files and binary"
	@echo "  re           - Rebuild from scratch"
	@echo "  install-deps - Install SDL2 dependencies (Linux/apt)"
	@echo "  check-deps   - Check if dependencies are installed"
	@echo "  run          - Build and run with default map"
	@echo "  help         - Show this help message"

.PHONY: all clean fclean re install-deps check-deps run help
