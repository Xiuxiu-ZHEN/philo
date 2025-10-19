/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xzhen <xzhen@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/20 11:56:36 by roarslan          #+#    #+#             */
/*   Updated: 2025/10/19 04:12:08 by xzhen            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"
/*
#include <sys/time.h>
struct timeval {
    time_t      tv_sec;   // 秒数
    suseconds_t tv_usec;  // 微秒数（百万分之一秒）
	};
----------------------------
int gettimeofday(struct timeval *tv, struct timezone *tz);
用 tv 返回当前时间（精度到微秒）
一般第二个参数 tz 传 NULL 就行
-----------------------------------
为什么不用 time() 函数？
因为 time(NULL) 只能精确到“秒”，不够细
-----------------------------------------
/*获取当前的时间戳，单位是毫秒（ms）*/
long long int	get_time(void)
{
	struct timeval	current_time;

	if (gettimeofday(&current_time, NULL) == -1)//如果失败，返回 -1
		return (0);
	return ((long long int)current_time.tv_sec * 1000 \
		+ (long long int)current_time.tv_usec / 1000);
}
/*
一、为什么不用系统自带的 usleep(nb * 1000)？

在普通程序里你可能会写：usleep(nb * 1000);  // 睡 nb 毫秒
但在哲学家项目里，这种写法会有两个问题：
	1.睡死不醒（阻塞太久）
	如果在哲学家睡觉的这段时间，有别的哲学家死了，usleep() 也不会被打断。
	所以即使全局已经该结束，它也要“睡完再醒”，导致反应迟钝。
	2.精度不足
 	usleep() 接受的是微秒，但系统调度 + 线程延迟常常导致实际睡眠时间比你设的要长。
	如果哲学家本来 800ms 就该死，你一觉睡 801ms，死亡检测可能会延迟打印或错过 10ms 的窗口。
	
	解决办法：不要“一觉睡到底”，而是“分段小睡 + 轮询时间 + 随时能被打断”。
	这就是你这段 ft_usleep() 的目的。
*/
///long nb要睡的时间（单位：毫秒),t_philo *philo)当前哲学家，用来访问全局的 death_flag（死亡标志）。
void	ft_usleep(long nb, t_philo *philo)
	struct timeval	start;//用系统时间结构体来测时间差。
	struct timeval	end;//用系统时间结构体来测时间差。
	long			elapsed;//已经睡了多久（毫秒）。

	if (nb <= 0)//如果睡的时间小于等于 0，就直接返回，没必要循环。
		return ;
	gettimeofday(&start, NULL);
	elapsed = 0;//初始化累计睡眠时间。
	while (elapsed < nb)
	{
		//计算当前时间与起点的差（毫秒数），看看睡了多久。只要没睡够（elapsed < nb），就继续循环。
		gettimeofday(&end, NULL);
		elapsed = (end.tv_sec - start.tv_sec) * 1000
			+ (end.tv_usec - start.tv_usec) / 1000;
		//这一段是精髓！
		/*
		1.这里在循环里不断地检查全局死亡标志 death_flag。
		一旦有人死了（即 monitoring 线程设置 death_flag = 1），
		当前哲学家立刻停止睡眠，不再继续执行后续操作。
		这样可以让所有哲学家在“有人死后”几乎立刻停下来，
		避免出现 “有人还在继续吃/打印” 的延迟。
		2.为什么要加锁？
		因为多个线程可能同时读写 death_flag，要防止数据竞争,所以在读death flag的时候要加锁*/
		pthread_mutex_lock(&philo->data->thread_lock);
		if (philo->data->death_flag == 1)
		{
			pthread_mutex_unlock(&philo->data->thread_lock);
			return ;
		}
		pthread_mutex_unlock(&philo->data->thread_lock);
		usleep(50);
		/*
		让线程短暂睡一下（50 微秒 = 0.05 毫秒），再继续循环。
		这就实现了一个“细粒度睡眠”：
			“睡一点 → 看看时间到了没 → 看看有没有人死 → 再睡一点 ……”
		这样既保证不会 CPU 占用过高（每次都 usleep(50) 让出 CPU），
		又保证能在 10ms 内响应死亡事件。*/
	}
}
