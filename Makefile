CFLAGS = -Wall -Wextra -Werror

NAME = cub3D

CMAIN = cub3d.c

CTOKT = toolkit/ft_str.c \
		toolkit/ft_get_next_line.c \
		toolkit/ft_str_utils.c \
		toolkit/ft_nbr.c \
		toolkit/ft_split.c

CPARS = parsing/parsing.c \
		parsing/c_img.c \
		parsing/c_map.c \
		parsing/c_map_utils.c \
		parsing/c_map_helper.c \
		parsing/c_map_extention.c \
		parsing/c_data.c \
		parsing/c_data_utils.c

CRACA = raycasting/ft_loading_window.c	\
		raycasting/ft_init.c 				\
		raycasting/bonus_move_mouse.c		\
		raycasting/ft_treatment_keys.c	\
		raycasting/ft_tre_wall_collision.c	\
		raycasting/ft_points_int.c			\
		raycasting/ft_points_int_util.c		\
		raycasting/ft_points_int_other_util.c	\
		raycasting/ft_git_height_of_wall.c	\
		raycasting/ft_git_pix_from_tex.c		\
		raycasting/ft_git_pix_from_tex_util.c	\
		raycasting/ft_close.c					\
		raycasting/ft_raycasting_util.c		\
		raycasting/bonus_tret_door.c		\
		raycasting/ft_init_keys.c

CMIMA = minimap/minimap.c \
		minimap/minimap_utils.c \
		minimap/full_map.c

BCPARS = bonus/parsing/parsing_bonus.c \
		bonus/parsing/c_img_bonus.c \
		bonus/parsing/c_map_bonus.c \
		bonus/parsing/c_map_utils_bonus.c \
		bonus/parsing/c_map_helper_bonus.c \
		bonus/parsing/c_data_bonus.c

OMAIN = $(CMAIN:.c=.o)
OTOKT = $(CTOKT:.c=.o)
OPARS = $(CPARS:.c=.o)
ORACA = $(CRACA:.c=.o)
OMIMA = $(CMIMA:.c=.o)

BOPARS = $(BCPARS:.c=.o)

all: $(NAME)
bonus: $(NAME)

$(NAME): $(OMAIN) $(OTOKT) $(OPARS) $(ORACA) $(OMIMA)
	@echo "Compiling done...!!! \033[1;32m$@\033[0m"
	@cc $(CFLAGS) $^ -lmlx -framework OpenGL -framework Appkit -o $@

$(OMAIN): %.o: %.c toolkit/toolkit.h raycasting/head_cub3D.h parsing/parsing.h minimap/minimap.h cub3d.h
	@echo "Compiling ...!!! \033[1;32m$<\033[0m"
	@cc $(CFLAGS) -c $< -o $@

$(OTOKT): %.o: %.c toolkit/toolkit.h
	@echo "Compiling ...!!! \033[1;32m$<\033[0m"
	@cc $(CFLAGS) -c $< -o $@

$(OPARS): %.o: %.c toolkit/toolkit.h parsing/parsing.h
	@echo "Compiling ...!!! \033[1;32m$<\033[0m"
	@cc $(CFLAGS) -c $< -o $@

$(OMIMA): %.o: %.c toolkit/toolkit.h parsing/parsing.h minimap/minimap.h
	@echo "Compiling ...!!! \033[1;32m$<\033[0m"
	@cc $(CFLAGS) -c $< -o $@

$(ORACA): %.o:%.c toolkit/toolkit.h raycasting/head_cub3D.h parsing/parsing.h minimap/minimap.h
	@echo "Compiling ...!!! \033[1;32m$<\033[0m"
	@cc $(CFLAGS) -c $< -o $@


clean:
	@echo "Cleaning SRC...!!! \033[1;31m$(OMAIN) $(OTOKT) $(OPARS) $(ORACA) $(OMIMA)\033[0m\n"
	@rm -rf $(OMAIN) $(OTOKT) $(OPARS) $(ORACA) $(OMIMA)

fclean: clean
	@echo "Cleaning EX...!!! \033[1;31m$(NAME)\033[0m\n"
	@rm -rf $(NAME)

re: fclean all