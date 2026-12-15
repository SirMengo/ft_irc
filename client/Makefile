NAME = client

CPP = c++
CPPFLAGS = -Wall -Wextra -Werror -std=c++98

SRC = client.cpp
OBJ = $(SRC:.cpp=.o)

all: $(NAME)

$(EXEC): $(OBJ)
		@echo "$(BG_BLUE)$(BLACK)[CREATE] MEGAAAAAphone *-* $(EXEC)$(RESET)"
		@$(CC) $(CFLAGS) $(OBJ) -o $(EXEC)

$(OBJ_DIR)/%.o: %.cpp
		@mkdir -p $(OBJ_DIR)
		@$(CC) $(CFLAGS) -c $< -o $@

clean:
		@rm -rf $(OBJ_DIR)

fclean: clean
		@echo " 🗑️  Andou, andou e no lixo parouu!"
		@rm -f $(EXEC)

git:
	@git add .
	@git commit -m "$(m)"
	@git push

norma:
		@norminette .

re: fclean all

.PHONY: all clean fclean re