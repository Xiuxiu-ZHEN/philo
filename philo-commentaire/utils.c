/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xzhen <xzhen@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/20 12:01:32 by roarslan          #+#    #+#             */
/*   Updated: 2025/10/19 04:29:30 by xzhen            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	ft_isdigit(int c)
{
	if (c >= '0' && c <= '9')
		return (1);
	return (0);
}

int	is_num(char **av)
{
	int	i;
	int	j;

	i = 1;
	while (av[i])
	{
		j = 0;
		while (av[i][j])
		{
			if (!ft_isdigit(av[i][j]))
				return (0);
			j++;
		}
		i++;
	}
	return (1);
}

int	ft_atoi(char *str)
{
	int		i;
	long	nb;
	int		sign;

	i = 0;
	nb = 0;
	sign = 1;
	if (ft_strlen(str) > 10)
		return (-1);
	while ((str[i] >= 9 && str[i] <= 13) || str[i] == 32)
		i++;
	if (str[i] == '-' || str[i] == '+')
	{
		if (str[i] == '-')
			sign = -1;
		i++;
	}
	while (str[i] >= '0' && str[i] <= '9')
	{
		nb = nb * 10 + str[i] - '0';
		i++;
	}
	if ((sign == 1 && nb > 2147483648) || (sign == -1 && nb < -2147483647))
		return (-1);
	return ((nb * sign));
}

int	ft_strlen(char *str)
{
	int	i;

	i = 0;
	while (str[i])
		i++;
	return (i);
}
//这个函数用于释放程序运行时分配的资源，比如哲学家数组、互斥锁、叉子等。参数 n 控制“清理的程度”。
//data：全局数据结构，保存了所有资源；
//n：释放级别（0/1/2）
void	ft_free(t_data *data, int n)
{
	int	i;//变量 i，用于循环

	i = 0;
	if (n == 2)//彻底清理（用于正常结束时）
	{
		while (i < data->number_of_philosophers)//循环遍历每一个哲学家
		{
			pthread_mutex_destroy(&data->forks[i]);//销毁每把叉子的互斥锁
			pthread_mutex_destroy(&data->philo[i].eat_lock);//销毁每个哲学家独有的吃饭锁（保护 last_meal 等关键字段）。
			i++;
		}/*为什么没有销毁这两个指针 r_fork / l_fork 所指向的 mutex？
		因为 r_fork 和 l_fork 只是指针，指向的是 data->forks[i] 这个共享的 mutex 数组中的元素，而这些 mutex 已经在这里被统一销毁了：pthread_mutex_destroy(&data->forks[i]);
		虽然data->forks也是数组,但是：data->forks 是一块真正 malloc() 出来的锁数组，每个元素都是实际的 pthread_mutex_t。而 philo[i].l_fork / r_fork 只是这些锁的“引用”*/
		pthread_mutex_destroy(&data->thread_lock);//摧毁thread_lock：控制线程状态访问
		pthread_mutex_destroy(&data->print_lock);//摧毁print_lock：控制打印输出的互斥
	}
	if (n == 1)//初始化失败后，释放部分 mutex（首个哲学家 + 基础锁）
	{
		pthread_mutex_destroy(data->forks);
		pthread_mutex_destroy(&data->philo[0].eat_lock);
		pthread_mutex_destroy(&data->thread_lock);
		pthread_mutex_destroy(&data->print_lock);
		return ;
	}
	free(data->philo);//简单释放（只释放 malloc 分配的内存）
	free(data->forks);//简单释放（只释放 malloc 分配的内存）
}
/*
             ┌───────────────┐
             │ ft_free(data, n) │
             └───────────────┘
                     │
        ┌────────────┼────────────┐
        │                         │
     n == 2                      n == 1
        │                         │
 循环销毁全部 mutex     销毁第 0 个哲学家的锁
 销毁 thread_lock         销毁 forks[0] 的锁
 销毁 print_lock          销毁 thread_lock
                            销毁 print_lock
        │                         │
        └──────┬──────────────────┘
               │
           free(philo)
           free(forks)
*/

