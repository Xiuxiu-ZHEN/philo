/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   actions.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xzhen <xzhen@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/19 01:10:35 by xzhen             #+#    #+#             */
/*   Updated: 2025/10/19 01:10:38 by xzhen            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	eat(t_philo *philo)
{
	t_data	*data;

	data = philo->data;
	ft_print_messsage(philo, "is eating");
	pthread_mutex_lock(&philo->eat_lock);
	philo->last_meal = get_time() - data->start_time;
	philo->eating = 1;
	philo->meals_eaten++;
	pthread_mutex_unlock(&philo->eat_lock);
	ft_usleep(data->time_to_eat, philo);
	pthread_mutex_lock(&philo->eat_lock);
	philo->eating = 0;
	pthread_mutex_unlock(&philo->eat_lock);
}

void	put_forks_down(t_philo *philo)
{
	if (philo->id % 2 == 0)
	{
		pthread_mutex_unlock(philo->r_fork);
		pthread_mutex_unlock(philo->l_fork);
	}
	else
	{
		pthread_mutex_unlock(philo->l_fork);
		pthread_mutex_unlock(philo->r_fork);
	}
}

void	take_forks(t_philo *philo)
{
	if (philo->id % 2 == 0)
	{
		pthread_mutex_lock(philo->l_fork);
		ft_print_messsage(philo, "has taken a fork");
		pthread_mutex_lock(philo->r_fork);
		ft_print_messsage(philo, "has taken a fork");
	}
	else
	{
		pthread_mutex_lock(philo->r_fork);
		ft_print_messsage(philo, "has taken a fork");
		pthread_mutex_lock(philo->l_fork);
		ft_print_messsage(philo, "has taken a fork");
	}
}

void	sleeping(t_philo *philo)
{
	t_data	*data;

	data = philo->data;
	pthread_mutex_lock(&philo->data->thread_lock);
	if (philo->data->death_flag == 1)
	{
		pthread_mutex_unlock(&philo->data->thread_lock);
		return ;
	}
	pthread_mutex_unlock(&philo->data->thread_lock);
	ft_print_messsage(philo, "is sleeping");
	ft_usleep(data->time_to_sleep, philo);
}

void	thinking(t_philo *philo)
{
	t_data	*data;

	data = philo->data;
	pthread_mutex_lock(&philo->data->thread_lock);
	if (philo->data->death_flag == 1)
	{
		pthread_mutex_unlock(&philo->data->thread_lock);
		return ;
	}
	pthread_mutex_unlock(&philo->data->thread_lock);
	ft_print_messsage(philo, "is thinking");
	ft_usleep(data->time_to_think, philo);
}
