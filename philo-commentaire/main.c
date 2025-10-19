/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xzhen <xzhen@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/28 10:48:31 by roarslan          #+#    #+#             */
/*   Updated: 2025/10/19 16:25:50 by xzhen            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"
//打印哲学家的状态信息（如“拿到叉子”、“正在吃饭”"死了"等）
void	ft_print_messsage(t_philo *philo, char *str)
{
	t_data			*data;//声明两个局部变量：data：指向全局数据结构 t_data; 
	long long int	time;//time：用于保存当前的时间戳

	data = philo->data;//获取当前哲学家对应的全局数据指针
	pthread_mutex_lock(&philo->data->thread_lock);//加锁，防止在检查 death_flag 时被其他线程干扰（数据同步）
	if (philo->data->death_flag == 1)//如果已有哲学家死亡，就不打印消息了。
	{
		pthread_mutex_unlock(&philo->data->thread_lock);//解锁并提前返回，防止继续输出信息。
		return ;
	}
	pthread_mutex_unlock(&philo->data->thread_lock);//如果没有死亡，解锁 thread_lock
	pthread_mutex_lock(&data->print_lock);//加锁打印锁，防止多个线程同时打印造成信息混乱
	time = get_time() - data->start_time;//计算当前相对于开始时间的时间差（单位毫秒），用作时间戳
	printf("%lld %d %s\n", time, philo->id, str);//格式化输出哲学家的状态,比如:123 2 is eating
	pthread_mutex_unlock(&data->print_lock);//打印完毕后释放打印锁
}
/*👉 处理“只有一个孤独的哲学家”的特殊情况:只有一把叉子，他拿了以后就永远等不到第二把 → 吃不到 → 必死。
*/
void	ft_one_philo(t_philo *philo)
{
	t_data	*data;

	data = philo->data;
	pthread_mutex_lock(philo->l_fork);// 拿起左边唯一一把叉子
	ft_print_messsage(philo, "has taken a fork");// 打印：拿起叉子
	ft_usleep(data->time_to_die, philo);// 等待“死亡时间” → 模拟他等着饿死
	pthread_mutex_unlock(philo->l_fork);// 放下叉子（已经没意义了）
	pthread_mutex_destroy(philo->l_fork);// 销毁这把锁
	pthread_mutex_destroy(&philo->eat_lock);// 销毁哲学家的内部锁
	pthread_mutex_destroy(&philo->data->print_lock);// 销毁打印锁（只有一人，不怕乱)
}
/* 👉防止一开始大家都抢叉子 → 死锁”
*/
void	ft_start_routine(t_philo *philo)
{
	if (philo->data->number_of_philosophers % 2 == 0 && philo->id % 2 == 0)
		thinking(philo);//如果人数是偶数 && 我的编号是偶数/就先think
	else if (philo->data->number_of_philosophers % 2 == 1
		&& (philo->id % 2 == 0//如果人数是奇数&&（我是偶数编号或最后一个）/就先think
			|| philo->id == philo->data->number_of_philosophers))
		thinking(philo);
}
/*routine() 是每个哲学家线程执行的主函数，负责：
判断是否能开始 → 吃饭 → 睡觉 → 思考，不断重复，直到检测到有哲学家死亡。*/
void	*routine(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;//你是把这个 void 指针类型的参数强制转换为你真正要用的类型 t_philo *，然后存在 philo 里
	//检查全局死亡标志death_flag，防止已经有人死还继续启动
	pthread_mutex_lock(&philo->data->thread_lock);//加锁 → 从而安全访问 death_flag 等共享状态,防止多个线程同时访问 data->thread_lock 保护的共享变量（比如 death_flag），从而避免数据竞争（data race）。
	if (philo->data->death_flag == 1)
		return (pthread_mutex_unlock(&philo->data->thread_lock), NULL);//先执行解锁操作，然后返回 NULL
	pthread_mutex_unlock(&philo->data->thread_lock);//解锁
	//特殊处理：只有一个哲学家时（拿不到两把叉子）
	if (philo->data->number_of_philosophers == 1)
		return (ft_one_philo(philo), NULL);
	ft_start_routine(philo);//启动策略（节奏控制，防止死锁）
	//无限循环（“哲学家的轮回”），你可以读作：while (哲学家还活着 && 还没吃饱)
	while (42)
	{
		take_forks(philo);//🥢 分奇偶数拿叉子,打印信息
		eat(philo);//设置状态为“正在吃饭”，记录吃饭时间戳，增加吃饭次数
		put_forks_down(philo);//释放左右手 mutex（叉子）
		sleeping(philo);//调用 usleep() 暂停指定时间，模拟“打盹”
		thinking(philo);//如果是奇数哲学家，还会多思考一会儿，用来防止死锁
		pthread_mutex_lock(&philo->data->thread_lock);
		if (philo->data->death_flag == 1)//如果全局标志被设置（有哲学家饿死），就退出这个线程。
			return (pthread_mutex_unlock(&philo->data->thread_lock), NULL);
		pthread_mutex_unlock(&philo->data->thread_lock);
	}
	pthread_mutex_unlock(&philo->data->thread_lock);
	return (NULL);
}
/*routine(philo)
   │
   ├── 判断是否已死亡 → 是 → 退出
   ├── 判断是否只有一个哲学家 → 是 → 模拟死亡
   ├── 初始节奏调控（错开）
   │
   └── while (哲学家活着)
         ├── 拿叉子
         ├── 吃饭
         ├── 放叉子
         ├── 睡觉
         ├── 思考
         └── 检查是否有人死亡 → 是 → 退出
*/

/*
程序的命令行参数格式是：
./philo number_of_philosophers time_to_die time_to_eat time_to_sleep [number_of_times_each_philosopher_must_eat]
也就是说：

前四个参数是必填的：
number_of_philosophers：哲学家的数量（也是叉子的数量）
time_to_die：哲学家在多少毫秒内没吃饭就会死亡
time_to_eat：吃饭所需时间（毫秒）
time_to_sleep：睡觉所需时间（毫秒）
第五个参数是可选的：
[number_of_times_each_philosopher_must_eat]：如果提供，表示每个哲学家必须吃多少次，全部吃完后模拟结束；如果不提供，模拟在有哲学家“死亡”时结束。

当你运行程序时：
如果输入 4 个参数（加上程序名 ./philo，总共是 5 个参数），是合法的；
如果输入 5 个参数（加上程序名 ./philo，总共是 6 个参数），也是合法的；
其他数量都说明输入错误。
*/
int	main(int ac, char **av)
{
	t_data	data;//定义主数据结构，包含哲学家数组、锁...

	if (ac != 5 && ac != 6)//如果参数不是 5 或 6 个，打印错误信息，退出
		return (printf("%sError\nWrong input\n%s", RED, RESET), 1);//在终端中用红色显示“Error”和“Wrong input”，然后恢复默认颜色。/%s是格式占位符,第一个 %s用于插入 RED,第二个 %s用于插入 RESET/printf("%s", "hi");
	if (!data_init(&data, ac, av))//如果初始化全局配置（人数、时间、flag、mutex等）失败，退出
		return (printf("%sError\nWrong initialisation\n%s", RED, RESET), 1);
	if (!ft_allocate(&data))//分配哲学家数组、叉子、锁等资源失败，退出
		return (printf("%sError\n%s", RED, RESET), 1);
	if (!thread_init(&data))//为每个哲学家创建一个线程(执行 routine 函数)失败,退出
		return (ft_free(&data, 0), printf("%sError.\n%s", RED, RESET), 1);
	if (data.number_of_philosophers != 1)//根据哲学家数量决定清理资源的深度（因为单个哲学家会触发不同的处理函数）
		ft_free(&data, 2);
	else
		ft_free(&data, 0);
	return (0);//程序成功退出
/* n = 0：释放最基础的资源（比如：只释放当前哲学家相关的锁）。
n = 1：多释放一点（比如：连哲学家的数组、线程指针也一起清掉）。
n = 2：把所有资源都清干净（比如：所有叉子、所有锁、整个程序用到的结构体统统释放）。 */
}
