/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xzhen <xzhen@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/19 01:12:12 by xzhen             #+#    #+#             */
/*   Updated: 2025/10/19 01:12:17 by xzhen            ###   ########.fr       */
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

void	ft_free(t_data *data, int n)
{
	int	i;

	i = 0;
	if (n == 2)
	{
		while (i < data->number_of_philosophers)
		{
			pthread_mutex_destroy(&data->forks[i]);
			pthread_mutex_destroy(&data->philo[i].eat_lock);
			i++;
		}
		pthread_mutex_destroy(&data->thread_lock);
		pthread_mutex_destroy(&data->print_lock);
	}
	if (n == 1)
	{
		pthread_mutex_destroy(data->forks);
		pthread_mutex_destroy(&data->philo[0].eat_lock);
		pthread_mutex_destroy(&data->thread_lock);
		pthread_mutex_destroy(&data->print_lock);
		return ;
	}
	free(data->philo);
	free(data->forks);
}
