/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   actions.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xzhen <xzhen@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/23 12:59:39 by roarslan          #+#    #+#             */
/*   Updated: 2025/10/19 15:31:30 by xzhen            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"


/*一共5个actions:
拿叉子
吃
放下叉子
睡觉
思考

/*
为什么锁的是eat_lock,改写的是last_meal和eating,meals_eaten这些:
*/
void	eat(t_philo *philo)
{
	t_data	*data;

	data = philo->data;
	ft_print_messsage(philo, "is eating");// 打印：正在吃饭
	pthread_mutex_lock(&philo->eat_lock);// 我决定，用 eat_lock这把锁来保护这三个变量!!!把门上锁,锁住这个哲学家的“吃饭状态锁”,开始操作
	philo->last_meal = get_time() - data->start_time; // 记录当前时间（用于后面判断是否饿死）
	philo->eating = 1;// 标记：正在吃饭
	philo->meals_eaten++; // 吃饭次数 +1
	pthread_mutex_unlock(&philo->eat_lock);// 写完了,打开锁离开
	ft_usleep(data->time_to_eat, philo);// 让哲学家“吃饭”吃 time_to_eat 毫秒的时间，通过休眠（sleep）来模拟吃饭的过程
	pthread_mutex_lock(&philo->eat_lock);//在吃饭结束之后，把 eating 状态标志设置为 0（不再吃饭），并且用互斥锁保护这个操作，防止其他线程（比如监控线程）读到错误的状态
	philo->eating = 0;
	pthread_mutex_unlock(&philo->eat_lock);
}
//偶数哲学家先放右边,再放左边;奇数先放左边再放右边
void	put_forks_down(t_philo *philo)
{
	if (philo->id % 2 == 0)//如果id是偶数
	{
		pthread_mutex_unlock(philo->r_fork);//先放右边叉子 → 再放左边叉子
		pthread_mutex_unlock(philo->l_fork);
	}
	else
	{
		pthread_mutex_unlock(philo->l_fork);//  先放左边 → 再放右边
		pthread_mutex_unlock(philo->r_fork);
	}
}
/*哲学家要“拿起左右两把叉子”，才能开始吃饭。
这段代码的本质是：
防止死锁！ 用“奇偶分流策略”，错开拿叉子的顺序。一旦进了主循环，哲学家开始重复：拿叉子 → 吃饭 → 睡觉 → 思考 → 再次拿叉子...
如果不再有机制控制，在第二轮、第三轮就有可能一起撞上！
🧨 为什么主循环中会“渐渐撞上”？原因：
1️⃣ usleep() 不是完全精准的（会有微小误差）:系统调度、线程调度、上下文切换会引入微秒级抖动
例如：
	P1 吃完休 200ms
	P2 吃完休了 202ms
	P3 吃完休了 201ms
这个误差一轮两轮你可能看不出，但运行 10 轮、20 轮之后，大家就会不知不觉跑“同步”了
2️⃣ 哲学家不是固定节奏，有的可能执行更快（CPU资源不平均）:CPU 时间片调度会让某个线程突然“跑得快”
导致：
	有人提前醒来
	有人后续吃饭时间延长
	最终一部分哲学家再次在同一时刻抢叉子
所以:按奇偶决定拿锁顺序 → 是永久性的死锁保护*/
//偶数哲学家先拿左边,再拿右边;奇数先拿右边再拿左边
void	take_forks(t_philo *philo)
{
	if (philo->id % 2 == 0)//如果这个哲学家的编号是偶数 
	{
		pthread_mutex_lock(philo->l_fork);//先拿左边的叉子//l_fork它是一个指向互斥锁的指针，这把锁本体存在于 data->forks[] 里
		ft_print_messsage(philo, "has taken a fork");
		pthread_mutex_lock(philo->r_fork);//再拿右边的叉子
		ft_print_messsage(philo, "has taken a fork");
	}
	else//如果是奇数编号
	{
		pthread_mutex_lock(philo->r_fork);//先拿右边的叉子
		ft_print_messsage(philo, "has taken a fork");
		pthread_mutex_lock(philo->l_fork);//再拿左边的叉子
		ft_print_messsage(philo, "has taken a fork");
	}
}
/*睡觉前先看一眼有没有死人*/
void	sleeping(t_philo *philo)
{
	t_data	*data;

	data = philo->data;
	pthread_mutex_lock(&philo->data->thread_lock);//🔒 加锁 → 查 death_flag
	if (philo->data->death_flag == 1)
	{
		pthread_mutex_unlock(&philo->data->thread_lock);
		return ;//💀 如果有人死了 → 马上 return
	}
	pthread_mutex_unlock(&philo->data->thread_lock);
	ft_print_messsage(philo, "is sleeping");//✅如果没死 → 打印,然后 ft_usleep(...) 模拟
	ft_usleep(data->time_to_sleep, philo);
}

void	thinking(t_philo *philo)
{
	t_data	*data;

	data = philo->data;
	pthread_mutex_lock(&philo->data->thread_lock);//🔒 加锁 → 查 death_flag
	if (philo->data->death_flag == 1)
	{
		pthread_mutex_unlock(&philo->data->thread_lock);
		return ;//💀 如果有人死了 → 马上 return
	}
	pthread_mutex_unlock(&philo->data->thread_lock);
	ft_print_messsage(philo, "is thinking");//✅如果没死 → 打印,然后 ft_usleep(...) 模拟
	ft_usleep(data->time_to_think, philo);
}
