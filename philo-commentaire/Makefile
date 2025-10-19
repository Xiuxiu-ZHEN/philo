# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: xzhen <xzhen@student.42.fr>                +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/03/19 13:23:40 by roarslan          #+#    #+#              #
#    Updated: 2025/10/04 20:33:58 by xzhen            ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = philo 
# //最终生成的可执行文件名

CC = cc

CFLAGS = -Wall -Werror -Wextra 
# //编译参数：警告全开并当作错误

SRC = main.c \
		time.c \
		utils.c \
		init.c \
		actions.c \
		monitoring.c

HEADER = philo.h

OBJ_DIR = obj 

OBJ = $(addprefix $(OBJ_DIR)/, $(SRC:.c=.o))
# 这两个部分的作用是将suoyou .c 文件转换为对应的 .o 文件，并保存在 obj/ 目录中。
# 例如：main.c 会变成 obj/main.o

# （主菜制作）
all: $(NAME)
# all 是默认目标，会触发 $(NAME) 的构建。

$(NAME): $(OBJ) $(HEADER)
	$(CC) $(CFLAGS) $(SRC) -o $(NAME)
# 构建 $(NAME)（即 philo）时，会依赖 .o 文件和头文件,
# 编译命令会直接将源文件编译为最终程序（这里未使用 .o 文件，而是直接用 .c 编译，简化了流程但不利于增量编译优化）

# （每个配料的处理）
$(OBJ_DIR)/%.o: %.c $(HEADER)
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@
# 第一条规则是 将源文件编译为 obj/ 目录下的目标文件，并确保目录存在。

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@
# 第二条是一个冗余规则，没用上（用于非 obj/ 路径的目标文件）

clean:
	rm -rf $(OBJ_DIR)
# clean 删除对象文件目录

fclean: clean
	rm -f $(NAME)
# fclean 删除可执行文件 + 对象目录

re: fclean all
# re 执行一次“完全重做”：清理后重新编译。

.PHONY: clean fclean re all
# 防止文件名与规则重名时发生冲突，比如若目录下有名为 clean 的文件，make clean 就会出错，这行声明避免此类问题。