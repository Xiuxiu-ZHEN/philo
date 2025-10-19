/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xzhen <xzhen@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/19 00:51:46 by xzhen             #+#    #+#             */
/*   Updated: 2025/10/19 00:53:39 by xzhen            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h" 

int	ft_allocate(t_data *data)
{
	data->philo = malloc(sizeof(t_philo) * data->number_of_philosophers);
	if (!data->philo)
		return (free(data), 0);
	data->forks = malloc(sizeof(pthread_mutex_t) \
		* data->number_of_philosophers);
	if (!data->forks)
		return (ft_free(data, 0), 0);
	if (!philo_init(data))
		return (ft_free(data, 0), 0);
	return (1);
}

int	data_init(t_data *data, int ac, char **av)
{
	if (!is_num(av))
		return (0);
	data->number_of_philosophers = ft_atoi(av[1]);
	data->time_to_die = ft_atoi(av[2]);
	data->time_to_eat = ft_atoi(av[3]);
	data->time_to_sleep = ft_atoi(av[4]);
	if (ac == 6)
		data->tte = ft_atoi(av[5]);
	else
		data->tte = 0;
	if (data->number_of_philosophers < 1 || data->number_of_philosophers > 200
		|| data->time_to_sleep < 1 || data->time_to_eat < 1
		|| data->time_to_die < 1 || (ac == 5 && data->tte < 0))
		return (0);
	if (ac == 5)
		data->tte = -1;
	data->death_flag = 0;
	data->start_time = get_time();
	data->time_to_think = data->time_to_eat
		* (1 + (data->number_of_philosophers % 2 == 1))
		- data->time_to_sleep;
	if (data->time_to_think < 0)
		data->time_to_think = 0;
	return (1);
}

void	forks_init(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->number_of_philosophers)
	{	
		pthread_mutex_init(&data->forks[i], NULL);
		pthread_mutex_init(&data->philo[i].eat_lock, NULL);
		i++;
	}
	pthread_mutex_init(&data->thread_lock, NULL);
	pthread_mutex_init(&data->print_lock, NULL);
	i = 0;
	while (i < data->number_of_philosophers)
	{
		data->philo[i].l_fork = &data->forks[i];
		data->philo[i].r_fork = &data->forks[(i + 1)
			% data->number_of_philosophers];
		i++;
	}
}

int	philo_init(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->number_of_philosophers)
	{
		data->philo[i].id = i + 1;
		data->philo[i].eating = 0;
		data->philo[i].meals_eaten = 0;
		data->philo[i].last_meal = 0;
		data->philo[i].death = 0;
		data->philo[i].full = 0;
		data->philo[i].data = data;
		i++;
	}
	forks_init(data);
	return (1);
}

int	thread_init(t_data *data)
{
	int	i;

	i = 0;
	pthread_mutex_lock(&data->thread_lock);
	while (i < data->number_of_philosophers)
	{
		if (pthread_create(&data->philo[i].thread, NULL, routine, \
			(void *)&data->philo[i]) != 0)
			return (pthread_mutex_unlock(&data->thread_lock), 0);
		i++;
	}
	pthread_mutex_unlock(&data->thread_lock);
	pthread_create(&data->monitor, NULL, &monitoring, (void *)data);
	i = 0;
	pthread_join(data->monitor, NULL);
	while (i < data->number_of_philosophers)
	{
		if (pthread_join(data->philo[i].thread, NULL) != 0)
			return (0);
		i++;
	}
	return (1);
}
