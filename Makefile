NAME				= webrender
CPP_FILES			= $(shell find . -type f -name "*.cpp")
OBJ_DIR				= obj
O_FILES				= $(CPP_FILES:%.cpp=$(OBJ_DIR)/%.o)
DEBUG				= 1
CPP_FLAGS			= -Wall -Werror -Wextra -I. -DDEBUG=$(DEBUG) -DSTANDALONE_TEST
LD_FLAGS			= -lOpenCL

all: $(NAME)

$(NAME): $(O_FILES)
	$(CXX) $(CPP_FLAGS) $^ $(LD_FLAGS) -o $@

$(OBJ_DIR)/%.o: %.cpp
	@mkdir -p "$(shell dirname $@)"
	$(CXX) $(CPP_FLAGS) -c $^ -o $@

clean:
	$(RM) -rf $(OBJ_DIR)

fclean: clean
	$(RM) -rf $(NAME)

re: fclean all

.PHONY: all clean fclean re
