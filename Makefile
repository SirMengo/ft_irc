NAME		= irc

 CPP			= c++
 CPPFLAGS	= -Wall -Wextra -Werror -std=c++98

CLIENT_DIR	= client
SERVER_DIR	= server
CLIENT_LIB	= $(CLIENT_DIR)/ megaphone.a
SERVER_LIB	= $(SERVER_DIR)/libserver.a

all: $(NAME)

# Relinks only if one of the libraries was actually rebuilt (newer than $(NAME)).
# Link order matters: libserver uses Client, so  megaphone comes after it.
$(NAME): $(SERVER_LIB) $(CLIENT_LIB)
	$( CPP) $( CPPFLAGS) $(SERVER_LIB) $(CLIENT_LIB) -o $(NAME)
	@echo "Compiled $(NAME)"

# FORCE makes the sub-make run every time; each sub-Makefile decides
# by itself whether anything needs rebuilding.
$(CLIENT_LIB): FORCE
	@$(MAKE) -C $(CLIENT_DIR)

$(SERVER_LIB): FORCE
	@$(MAKE) -C $(SERVER_DIR)

clean:
	@$(MAKE) -C $(CLIENT_DIR) clean
	@echo "!!!Cleaned Client!!!"
	@$(MAKE) -C $(SERVER_DIR) clean
	@echo "!!!Cleaned Server!!!"

fclean:
	@$(MAKE) -C $(CLIENT_DIR) clean
	@echo "!!!Cleaned Client!!!"
	@$(MAKE) -C $(SERVER_DIR) clean
	@echo "!!!Cleaned Server!!!"
	rm -f $(NAME)

re:
	$(MAKE) fclean
	$(MAKE) all

FORCE:

.PHONY: all clean fclean re FORCE