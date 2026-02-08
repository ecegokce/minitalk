NAME = server client
NAME_BONUS = server_bonus client_bonus

CC = cc
CFLAGS = -Wall -Wextra -Werror

PRINTF_DIR = ft_printf
PRINTF_LIB = $(PRINTF_DIR)/libftprintf.a

all: $(PRINTF_LIB) $(NAME)

bonus: $(PRINTF_LIB) $(NAME_BONUS)

$(NAME): $(PRINTF_LIB) server.c client.c
	$(CC) $(CFLAGS) server.c $(PRINTF_LIB) -o server
	$(CC) $(CFLAGS) client.c $(PRINTF_LIB) -o client

$(NAME_BONUS): $(PRINTF_LIB) server_bonus.c client_bonus.c
	$(CC) $(CFLAGS) server_bonus.c $(PRINTF_LIB) -o server_bonus
	$(CC) $(CFLAGS) client_bonus.c $(PRINTF_LIB) -o client_bonus

$(PRINTF_LIB):
	make -C $(PRINTF_DIR)

clean:
	make fclean -C $(PRINTF_DIR)
fclean: clean
	rm -rf $(NAME) $(NAME_BONUS)

re: fclean all
re_bonus: fclean bonus

.PHONY: all bonus clean fclean re re_bonus