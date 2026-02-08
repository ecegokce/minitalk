NAME    =	libftprintf.a

CC      = 	cc

FLAGS   = 	-Wall -Wextra -Werror

SRCS    =	ft_printf.c \
			ft_printf_utils.c

OBJS    =	ft_printf.o \
			ft_printf_utils.o

all     :	$(NAME)

$(NAME) : $(OBJS)
		$(CC) $(FLAGS) -c $(SRCS)
		ar rcs $(NAME) $(OBJS)

clean   :
		rm -f $(OBJS)

fclean  : clean
		rm -f $(NAME)

re      : fclean all

.PHONY : all clean fclean re
