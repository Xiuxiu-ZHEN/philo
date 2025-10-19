/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xzhen <xzhen@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/19 01:12:49 by xzhen             #+#    #+#             */
/*   Updated: 2025/10/19 01:12:53 by xzhen            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

long long int	get_time(void)
{
	struct timeval	current_time;

	if (gettimeofday(&current_time, NULL) == -1)
		return (0);
	return ((long long int)current_time.tv_sec * 1000 \
		+ (long long int)current_time.tv_usec / 1000);
}

void	ft_usleep(long nb, t_philo *philo)
{
	struct timeval	start;
	struct timeval	end;
	long			elapsed;

	if (nb <= 0)
		return ;
	gettimeofday(&start, NULL);
	elapsed = 0;
	while (elapsed < nb)
	{
		gettimeofday(&end, NULL);
		elapsed = (end.tv_sec - start.tv_sec) * 1000
			+ (end.tv_usec - start.tv_usec) / 1000;
		pthread_mutex_lock(&philo->data->thread_lock);
		if (philo->data->death_flag == 1)
		{
			pthread_mutex_unlock(&philo->data->thread_lock);
			return ;
		}
		pthread_mutex_unlock(&philo->data->thread_lock);
		usleep(50);
	}
}
