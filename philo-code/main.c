/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xzhen <xzhen@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/19 01:11:18 by xzhen             #+#    #+#             */
/*   Updated: 2025/10/19 01:11:28 by xzhen            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	ft_print_messsage(t_philo *philo, char *str)
{
	t_data			*data;
	long long int	time;

	data = philo->data;
	pthread_mutex_lock(&philo->data->thread_lock);
	if (philo->data->death_flag == 1)
	{
		pthread_mutex_unlock(&philo->data->thread_lock);
		return ;
	}
	pthread_mutex_unlock(&philo->data->thread_lock);
	pthread_mutex_lock(&data->print_lock);
	time = get_time() - data->start_time;
	printf("%lld %d %s\n", time, philo->id, str);
	pthread_mutex_unlock(&data->print_lock);
}

void	ft_one_philo(t_philo *philo)
{
	t_data	*data;

	data = philo->data;
	pthread_mutex_lock(philo->l_fork);
	ft_print_messsage(philo, "has taken a fork");
	ft_usleep(data->time_to_die, philo);
	pthread_mutex_unlock(philo->l_fork);
	pthread_mutex_destroy(philo->l_fork);
	pthread_mutex_destroy(&philo->eat_lock);
	pthread_mutex_destroy(&philo->data->print_lock);
}

void	ft_start_routine(t_philo *philo)
{
	if (philo->data->number_of_philosophers % 2 == 0 && philo->id % 2 == 0)
		thinking(philo);
	else if (philo->data->number_of_philosophers % 2 == 1
		&& (philo->id % 2 == 0
			|| philo->id == philo->data->number_of_philosophers))
		thinking(philo);
}

void	*routine(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	pthread_mutex_lock(&philo->data->thread_lock);
	if (philo->data->death_flag == 1)
		return (pthread_mutex_unlock(&philo->data->thread_lock), NULL);
	pthread_mutex_unlock(&philo->data->thread_lock);
	if (philo->data->number_of_philosophers == 1)
		return (ft_one_philo(philo), NULL);
	ft_start_routine(philo);
	while (42)
	{
		take_forks(philo);
		eat(philo);
		put_forks_down(philo);
		sleeping(philo);
		thinking(philo);
		pthread_mutex_lock(&philo->data->thread_lock);
		if (philo->data->death_flag == 1)
			return (pthread_mutex_unlock(&philo->data->thread_lock), NULL);
		pthread_mutex_unlock(&philo->data->thread_lock);
	}
	pthread_mutex_unlock(&philo->data->thread_lock);
	return (NULL);
}

int	main(int ac, char **av)
{
	t_data	data;

	if (ac != 5 && ac != 6)
		return (printf("%sError\nWrong input\n%s", RED, RESET), 1);
	if (!data_init(&data, ac, av))
		return (printf("%sError\nWrong input\n%s", RED, RESET), 1);
	if (!ft_allocate(&data))
		return (printf("%sError\n%s", RED, RESET), 1);
	if (!thread_init(&data))
		return (ft_free(&data, 0), printf("%sError.\n%s", RED, RESET), 1);
	if (data.number_of_philosophers != 1)
		ft_free(&data, 2);
	else
		ft_free(&data, 0);
	return (0);
}
