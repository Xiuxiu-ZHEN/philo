/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitoring.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xzhen <xzhen@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/17 14:31:34 by roarslan          #+#    #+#             */
/*   Updated: 2025/10/19 04:13:43 by xzhen            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"
/*检查某个哲学家是否已经饿死（即超过规定的时间没有进食）。
判定第 i 个哲学家是否“超时未进食”而死亡，并在死亡时打印死亡日志、置全局结束标志。*/
int	check_death(t_philo *philo, int *all_full, int *i)
{
	t_data		*data;
	long long	time_diff;

	data = philo->data;
	pthread_mutex_lock(&philo->eat_lock);//加锁确保数据一致
	time_diff = get_time() - data->start_time - philo->last_meal;//获取当前时间 - 哲学家上次进食的时间，得到时间差
	pthread_mutex_unlock(&philo->eat_lock);// 解锁
	if (time_diff > data->time_to_die)// 如果时间差超过哲学家死亡时间
	{
		ft_print_messsage(philo, "died");
		pthread_mutex_lock(&data->thread_lock);// 加锁，修改全局死亡标志
		data->death_flag = 1;// 设置死亡标志
		pthread_mutex_unlock(&data->thread_lock);
		return (1);// 说明哲学家死了
	}
	if (data->tte != -1)
		check_full(all_full, i, data);//检查是否所有哲学家都已经吃够了
	return (0);
}
/*检查某个哲学家是否吃够了饭
在开启了进食次数上限（tte != -1）的前提下，检查当前哲学家的吃饭次数是否已达标，用它来帮助统计“是否全员吃够”。*/
void	check_full(int *all_full, int *i, t_data *data)
{
	pthread_mutex_lock(&data->philo[*i].eat_lock);//锁住当前哲学家的吃饭锁
	if (data->philo[*i].meals_eaten <= data->tte)//如果该哲学家吃饭次数还没达到目标
		*all_full = 0;// 设置为“没有吃够”
	pthread_mutex_unlock(&data->philo[*i].eat_lock);// 解锁
}
/*监控所有哲学家的状态，检查是否有哲学家饿死，或者是否所有哲学家都吃够了次数。
监控线程主循环。不停扫一遍所有哲学家：有人死了就结束；若设置了上限且“全员吃够”也结束；否则短暂休眠再继续。*/
void	*monitoring(void *arg)
{
	t_data	*data;
	int		i;
	int		all_full;

	data = (t_data *)arg;// 获取全局数据
	while (42)//无限循环，不停监控
	{
		i = 0;
		all_full = 1;// 假设一开始所有哲学家都吃够了
		while (i < data->number_of_philosophers)// 遍历所有哲学家
		{
			check_death(&data->philo[i], &all_full, &i);// 检查每个哲学家是否死掉
			pthread_mutex_lock(&data->thread_lock);// 加锁，修改全局死亡标志
			if ((all_full == 1 && data->tte != -1) || data->death_flag == 1)// 如果所有哲学家吃够了，或者有哲学家死了
			{
				data->death_flag = 1;// 设置死亡标志
				return (pthread_mutex_unlock(&data->thread_lock), NULL);// 用return结束监控线程
			}
			pthread_mutex_unlock(&data->thread_lock);// 解锁
			i++;
		}
		usleep(50);// 每次检查后休眠50微秒
	}
	return (NULL);
}
