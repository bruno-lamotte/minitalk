NAME_S      = server
NAME_C      = client
CC          = cc
CFLAGS      = -Wall -Wextra -Werror

SRC_DIR     = src
INC_DIR     = inc
LIBFT_DIR   = libft

LIBFT       = $(LIBFT_DIR)/libft.a
LIBS        = -L$(LIBFT_DIR) -lft
INCLUDES    = -I$(INC_DIR) -I$(LIBFT_DIR)

SERVER_SRC  = server.c
CLIENT_SRC  = client.c

SRC_S       = $(addprefix $(SRC_DIR)/, $(SERVER_SRC))
SRC_C       = $(addprefix $(SRC_DIR)/, $(CLIENT_SRC))

OBJ_S       = $(SRC_S:.c=.o)
OBJ_C       = $(SRC_C:.c=.o)


all:        $(LIBFT) $(NAME_S) $(NAME_C)

$(LIBFT):
			@make -sC $(LIBFT_DIR)

$(NAME_S):  $(OBJ_S) $(LIBFT)
			$(CC) $(CFLAGS) $(OBJ_S) $(LIBS) -o $(NAME_S)

$(NAME_C):  $(OBJ_C) $(LIBFT)
			$(CC) $(CFLAGS) $(OBJ_C) $(LIBS) -o $(NAME_C)

$(SRC_DIR)/%.o: $(SRC_DIR)/%.c
			$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
			@make clean -sC $(LIBFT_DIR)
			@echo "Cleaning objects..."
			rm -f $(OBJ_S) $(OBJ_C)

fclean:     clean
			@make fclean -sC $(LIBFT_DIR)
			@echo "Cleaning executables..."
			rm -f $(NAME_S) $(NAME_C)

re:         fclean all

.PHONY:     all clean fclean re