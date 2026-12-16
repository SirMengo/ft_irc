NAME = ircserv

SERVER_DIR = server

all:
	$(MAKE) -C $(SERVER_DIR)

clean:
	$(MAKE) -C $(SERVER_DIR) clean

fclean:
	$(MAKE) -C $(SERVER_DIR) fclean

re: fclean all

.PHONY: all clean fclean re