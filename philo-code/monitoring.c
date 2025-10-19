/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitoring.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xzhen <xzhen@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/19 01:11:41 by xzhen             #+#    #+#             */
/*   Updated: 2025/10/19 01:11:45 by xzhen            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	check_death(t_philo *philo, int *all_full, int *i)
{
	t_data		*data;
	long long	time_diff;

	data = philo->data;
	pthread_mutex_lock(&philo->eat_lock);
	time_diff = get_time() - data->start_time - philo->last_meal;
	pthread_mutex_unlock(&philo->eat_lock);
	if (time_diff > data->time_to_die)
	{
		ft_print_messsage(philo, "died");
		pthread_mutex_lock(&data->thread_lock);
		data->death_flag = 1;
		pthread_mutex_unlock(&data->thread_lock);
		return (1);
	}
	if (data->tte != -1)
		check_full(all_full, i, data);
	return (0);
}

void	check_full(int *all_full, int *i, t_data *data)
{
	pthread_mutex_lock(&data->philo[*i].eat_lock);
	if (data->philo[*i].meals_eaten <= data->tte)
		*all_full = 0;
	pthread_mutex_unlock(&data->philo[*i].eat_lock);
}

void	*monitoring(void *arg)
{
	t_data	*data;
	int		i;
	int		all_full;

	data = (t_data *)arg;
	while (42)
	{
		i = 0;
		all_full = 1;
		while (i < data->number_of_philosophers)
		{
			check_death(&data->philo[i], &all_full, &i);
			pthread_mutex_lock(&data->thread_lock);
			if ((all_full == 1 && data->tte != -1) || data->death_flag == 1)
			{
				data->death_flag = 1;
				return (pthread_mutex_unlock(&data->thread_lock), NULL);
			}
			pthread_mutex_unlock(&data->thread_lock);
			i++;
		}
		usleep(50);
	}
	return (NULL);
}
