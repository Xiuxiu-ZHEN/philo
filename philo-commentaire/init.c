/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xzhen <xzhen@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/30 12:57:53 by roarslan          #+#    #+#             */
/*   Updated: 2025/10/19 15:25:30 by xzhen            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


/*
free() 可以释放任何一个通过 malloc(), calloc(), realloc()分配的 struct
ft_free是我写的用来free掉data的
*/
#include "philo.h" 
//为哲学家数组和叉子数组分配空间,初始化data//philo_init -> forks_init -> pthread_mutex_init
int	ft_allocate(t_data *data)
{	//分配哲学家数组 分配叉子数组
	data->philo = malloc(sizeof(t_philo) * data->number_of_philosophers);
	if (!data->philo)
		return (free(data), 0);//分配哲学家数组 → 如果失败，释放并退出
	data->forks = malloc(sizeof(pthread_mutex_t) \
		* data->number_of_philosophers);
	if (!data->forks)
		return (ft_free(data, 0), 0);//分配叉子数组 → 如果失败，释放并退出
	//初始化哲学家所有的数据结构也就是data里的t_philo *philo → 如果失败，释放并退出
	if (!philo_init(data))
		return (ft_free(data, 0), 0);
	return (1);//全部成功 → 返回 1
}
/*用来检查输入的data参数合法性
data_init把用户输入的参数装进程序能理解的结构中，并校验它们是否合理。
data_init检查用户输入的参数合不合法，并把它们转成数字，存进“全局信息表”中，给后续模拟用*/
int	data_init(t_data *data, int ac, char **av)
{
	//先看看用户输入的东西是不是都是!数字，比如有没有人输错成了 abc 之类的。如果有，那我就不干了，直接退出（返回 0）
	if (!is_num(av))
		return (0);
	data->number_of_philosophers = ft_atoi(av[1]);//把命令行的字符串数字一个个转成整数
	data->time_to_die = ft_atoi(av[2]);
	data->time_to_eat = ft_atoi(av[3]);
	data->time_to_sleep = ft_atoi(av[4]);
	//判断有没有写“每人吃几次”,也就是[number_of_times_each_philosopher_must_eat,
	//如果用户还写了第六个参数（比如说每人吃 7 次），我就记录下来。否则我先记成0 
	if (ac == 6)
		data->tte = ft_atoi(av[5]);
	else
		data->tte = -1;//如果用户直接就没写吃几次，就记成 -1 
	//检查这些数字合不合理.不能有人数是 0、负数、时间是负数、或者哲学家超过 200 个(创建大量线程（如 300+）时，还需要 mutex、堆栈空间，会导致：pthread_create失败,内存爆掉,系统卡顿甚至崩溃)
	if (data->number_of_philosophers < 1 || data->number_of_philosophers > 200
		|| data->time_to_sleep < 1 || data->time_to_eat < 1
		|| data->time_to_die < 1 || data->tte < 0)//在 Linux/macOS 系统中，usleep() 函数只能以“微秒”为单位暂停线程
		return (0);
	//初始化一些默认值
	data->death_flag = 0;
	data->start_time = get_time();//记录一下程序开始的时间，这样后面打印‘多少ms后发生了什么’才有参照点
	//这是哲学家项目里一个防死锁策略的核心:让一些哲学家“先思考一会儿”，再开始抢叉子，这样就错开了执行时机，可以避免冲突。
	/*
	吃饭 → 睡觉 → 思考 → 再次吃饭:
	每一轮，哲学家要等：sleep + think 的时间才能开始下一轮抢叉子吃饭,	
	这个时间（睡觉+思考）就叫做“节奏间隔”;
	我们希望“节奏间隔 = 吃饭时间”,因为这样就能保证“思考 + 睡觉 = 吃饭时间”,
	从而实现哲学家之间“节奏错开、不撞车”的安全策略，避免死锁;
	------------------------------------------------
	为什么要在哲学家是奇数的时候让time_to_eat * 2?????
	因为奇数时更容易死锁(完美闭环:循环等待 + 不可剥夺 + 请求资源)
	“偶数哲学家”更容易打破闭环的原因是:
	4可以分成 2+2，小组并行交错吃,而奇数没办法这么平均分组,总有一个“孤立者”打破不了等待链
	*/
	data->time_to_think = data->time_to_eat
		* (1 + (data->number_of_philosophers % 2 == 1))
		- data->time_to_sleep;
	if (data->time_to_think < 0)//万一前面的减法结果是负数，说明没时间思考了，那我就直接设成 0
		data->time_to_think = 0;
	return (1);//初始化成功
}
/*
为整张“圆桌”建立叉子与锁的对应关系，并把每个哲学家的“左、右叉子指针”连上去。
初始化所有 mutex（锁），包括：叉子锁、哲学家吃饭锁、打印锁、线程锁
建立每个哲学家“左右手叉子”的指向关系
也就是在这里，所有的哲学家才真正坐到桌子上，各自有了自己能拿的那两把叉子。
编号：   1       2     3      4      5
        🧠     🧠     🧠     🧠     🧠
      ↑     ↑      ↑      ↑     ↑
    f[1]  f[2]     F2     F3    F4

*/
void	forks_init(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->number_of_philosophers)//初始化锁
	{	
		pthread_mutex_init(&data->forks[i], NULL);
		pthread_mutex_init(&data->philo[i].eat_lock, NULL);
		i++;
	}
	pthread_mutex_init(&data->thread_lock, NULL);//初始化两个全局锁,分别是打印锁和哲学家线程锁
	pthread_mutex_init(&data->print_lock, NULL);
	i = 0;
	/*每个哲学家都“坐在一个圆桌上”，他左手拿自己的那把叉子（第 i 把），右手拿的是下一个哲学家的叉子（第 i+1 把）。
	取余 % 是为了让最后一个哲学家也能绕回第 0 把叉子*/
	while (i < data->number_of_philosophers)
	{
		data->philo[i].l_fork = &data->forks[i];//这里规定了:philo->l_fork 实际指向的是data->forks[某个索引] → 也就是真正的 pthread_mutex_t 锁
		data->philo[i].r_fork = &data->forks[(i + 1)//这里规定了:philo->r_fork 实际指向的是data->forks[某个索引] → 也就是真正的 pthread_mutex_t 锁
			% data->number_of_philosophers];
		i++;
	}
}
/*初始化每个哲学家的基本状态和与全局数据的连接，为后续线程运行做好准备*/
int	philo_init(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->number_of_philosophers) //把philo数组里每一个哲学家的结构体初始化.比如philo[1] philo[2]
	{
		data->philo[i].id = i + 1;//哲学家的编号，从 1 开始（不是从 0）
		data->philo[i].eating = 0;//eating 是一个状态标志：0 表示当前没在吃；表示正在吃。
		data->philo[i].meals_eaten = 0;//吃过的饭数量
		data->philo[i].last_meal = 0;//上一次吃饭的时间戳（毫秒）
		data->philo[i].death = 0;//0 表示还活着；1 表示他已经死。
		data->philo[i].full = 0;//所有人都饱了就是1
		data->philo[i].data = data;/*让每个哲学家保存一个指向全局数据结构的指针。
		作用：让 routine()（线程执行函数）可以访问全局参数（比如时间、锁、叉子数组）。例如在 routine() 里：
		printf("%d %d is eating\n",
        get_time() - philo->data->start_time, philo->id);
		如果没有 data 指针，线程就找不到这些全局信息。*/
		i++;
	}
	forks_init(data);//初始化叉子与锁的指向关系
	return (1);//初始化成功
}
/*
int pthread_create(pthread_t *thread,
                   const pthread_attr_t *attr,
                   void *(*start_routine)(void *),
                   void *arg);
pthread_t *thread: 输出线程ID，用于后续 join 或 detach
pthread_attr_t *attr: 线程属性，通常填 NULL（默认设置）
void *(*start_routine)(void *): 线程要执行的函数（函数指针）
void *arg: 传给线程函数的参数指针
*/
int	thread_init(t_data *data)//创建所有哲学家线程 + 创建监控线程 + 等待它们全部结束 + 回收资源。
{
	int	i;
	
	i = 0;
	//先把一个全局互斥量锁上，目的是在“批量创建线程的关键阶段”防止别的线程提前读取/修改共享状态
	pthread_mutex_lock(&data->thread_lock);//多线程项目中，在初始化或启动线程前加锁，可以防止状态混乱，确保数据一致
	while (i < data->number_of_philosophers)//为每个哲学家创建一个线程,每个 philo[i] 都会跑 routine() 函数,如果任何一个创建失败，就解锁并立即返回失败
	{
		if (pthread_create(&data->philo[i].thread, NULL, routine, \
			(void *)&data->philo[i]) != 0)//pthread_create() 是用来创建一个新的线程，让它去执行你指定的函数
			return (pthread_mutex_unlock(&data->thread_lock), 0);//create线程失败,unlock这个线程
		i++;
	}
	pthread_mutex_unlock(&data->thread_lock);//表示“线程创建工作”完成，允许其它线程访问共享资源了
	//再创建监控线程，入口是 monitoring，参数给整个 data，它会循环检查
		//是否有哲学家超时未吃而“死亡”；
		//是否全员吃够 tte 次（若 tte != -1）。
	pthread_create(&data->monitor, NULL, &monitoring, (void *)data);//这个线程专门通过monitoring来检查“有没有哲学家饿死、吃够”等全局状态,有的话会return
	i = 0;
	pthread_join(data->monitor, NULL);//就是说谁也别动monitor这个线程.pthread_join让调用monitor的线程等待另一个线程的结束，并回收该线程的资源。让 主线程（即启动其他线程的线程）等待 监控线程（data->monitor）的结束
	//等待每个哲学家完成自己的任务(吃睡思考)后回收占用的资源
	while (i < data->number_of_philosophers)//等待所有哲学家线程执行完，干净回收资源
	{
		if (pthread_join(data->philo[i].thread, NULL) != 0)//主线程等待 data->philo[i].thread 对应的哲学家线程执行完毕。也就是说，主线程会在每个哲学家线程完成它们的任务之后再继续执行。
			return (0);//这里传入了 NULL，表示：“我不需要知道这个线程返回了什么，只要等它结束就行。不需要接收它的返回值
		i++;
	}
	return (1);
}
