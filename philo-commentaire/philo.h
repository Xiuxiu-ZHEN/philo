/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xzhen <xzhen@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/19 13:21:56 by roarslan          #+#    #+#             */
/*   Updated: 2025/10/19 02:35:48 by xzhen            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <stdio.h>//printf
# include <sys/time.h>//gettimeofday()
# include <stdlib.h>//malloc() free() exit() atoi()
# include <pthread.h>
/*
pthread_t：线程类型
pthread_create()：创建哲学家线程
pthread_join() / pthread_detach()：等待线程结束或分离线程
pthread_mutex_t：互斥锁类型
pthread_mutex_init() / pthread_mutex_destroy()：初始化和销毁锁
pthread_mutex_lock() / pthread_mutex_unlock()：加锁与解锁（操作叉子等）
*/
# include <unistd.h>//usleep() write()
//ANSI code（全称 ANSI escape code）指的是一种在终端中控制文本样式和颜色的特殊编码序列。
//ANSI 转义码的格式通常是：\033[<code>m
/*\033 是转义字符（ESC，十进制值 27）
[ 是控制序列的开始
<code> 是具体的样式或颜色编号
m 表示“设置图形模式”（graphics mode）
*/
# define RED "\033[1;31m"//请用加粗的红色来显示后面输出的文字//ansi code
# define RESET "\033[1m"//其实不是一种颜色，而是一个ANSI 终端转义序列（escape code），表示——打开“粗体/高亮”模式（Bold 或 Bright）。
/* 
\033是 转义符 ESC（Escape） 的八进制表示，相当于十进制的 27。它告诉终端：“我接下来要发一个特殊的格式控制指令”;
[1;31m是 ESC 后面的指令，叫做 ANSI 控制码，用来控制输出的样式、颜色等;
1	加粗（bold）
31	红色 🔴
printf(RED "Error: Philosopher died\n" RESET):
	Error: Philosopher died 这一段是红色加粗;
	后面 RESET 会恢复字体样式为正常;
 */

 /* 
 pthread_t:线程类型
 	pthread_t tid;
 	pthread_create(&tid, NULL, routine, (void *)arg);
	这表示：创建了一个新线程，让它执行函数 routine，并传入参数 arg。
	第二个参数是 NULL，意思是：“我不想自己定义线程属性，请使用 系统默认的线程属性。”
 pthread_mutex_t:互斥锁类型	?????
	比如多个哲学家要一起 printf() 输出内容，如果不加锁，输出会乱
	示例用法：
		pthread_mutex_lock(&print_lock);
		printf("哲学家正在吃饭\n");
		pthread_mutex_unlock(&print_lock);

pthread_mutex_t * :互斥锁数组（动态）,是一个指向互斥锁的数组
	
 */
/*
typedef struct s_philo和typedef struct s_data是双向引用（互指关系）: 
👉s_philo 里的 struct s_data *data：
 让哲学家 → 能看到全局参数（如人数、时间、死亡标志等）/餐厅需要知道有哪些客人 
👉s_data 里的 t_philo *philo：
 让主控制器全局 → 能操作每个哲学家的状态/客人需要知道餐厅规则
*/
typedef struct s_data	t_data;//定义一个类型别名 t_data，等价于 struct s_data，方便后面使用

typedef struct s_philo//每个哲学家的个人档案
{	//init里有初始数值
	int				id;// 哲学家编号（从 1 开始）
	long long		last_meal;// 上一次吃饭的时间戳（ms）
	int				meals_eaten;// 吃饭次数（用于判断是否吃够）
	int				full;// 是否已经吃够了（布尔标志）
	int				eating;// 是否正在吃饭（布尔标志）
	int				death;// 是否死亡（布尔标志）
	struct s_data	*data;// 指向全局数据结构体?????
	pthread_t		thread;//thread 是一个“身份证”，代表这个哲学家目前所在线程
	pthread_mutex_t	*r_fork;// 指向右边叉子的互斥锁,某个&data->forks[i]
	pthread_mutex_t	*l_fork;// 指向左边叉子的互斥锁,某个&data->forks[i + 1]
	pthread_mutex_t	eat_lock;// 哲学家吃饭相关的互斥锁（保护 last_meal、meals_eaten）
}	t_philo;

typedef struct s_data//整个模拟系统的全局控制台
{
	int				number_of_philosophers;// 哲学家数量（也是叉子数量）
	int				time_to_die;// 哲学家在多久不吃饭会饿死（ms）
	int				time_to_eat;// 吃饭持续时间（ms）
	int				time_to_sleep;// 睡觉时间（ms）
	int				time_to_think; // 可选的思考时间
	int				tte;// 
	long long		start_time;// 程序开始时间戳
	int				death_flag;// 标志：是否有哲学家死亡
	pthread_t		monitor;// 监控线程（检查死亡/是否都吃完
	pthread_mutex_t	*forks;// 所有叉子的互斥锁 数组!
	pthread_mutex_t	print_lock;// 打印信息的互斥锁，避免输出重叠
	pthread_mutex_t	thread_lock;// 用于创建线程时的锁
	t_philo			*philo;// 所有哲学家结构体的 数组!
}	t_data;

//utils
int				ft_atoi(char *str);// 把字符串转为整数（类似 atoi）
int				ft_isdigit(int c);// 判断字符是否为数字
int				is_num(char **av);// 判断参数数组是否全是数字
int				ft_strlen(char *str);
void			ft_free(t_data *data, int n);

//time
long long int	get_time(void);// 获取当前时间（毫秒）
void			ft_usleep(long nb, t_philo *philo);// 自定义延迟函数，允许提前唤醒检查状态

//init
int				ft_allocate(t_data *data);// 分配内存（叉子、哲学家等）
int				data_init(t_data *data, int ac, char **av);// 初始化全局数据（命令行参数）
int				philo_init(t_data *data);// 初始化哲学家结构体
int				thread_init(t_data *data);// 创建哲学家线程
void			forks_init(t_data *data);// 初始化每个叉子的互斥锁

//main
void			*routine(void *arg);// 哲学家主线程逻辑（吃饭/睡觉/思考循环）
void			ft_print_messsage(t_philo *philo, char *str);// 打印当前状态信息，带时间戳

//monitoring
void			*monitoring(void *arg);// 独立监控线程，检查哲学家是否饿死
int				check_death(t_philo *philo, int *all_full, int *i);// 检查某个哲学家是否超时未进食
void			check_full(int *all_full, int *i, t_data *data);// 判断是否所有哲学家都吃饱了

//actions
void			put_forks_down(t_philo *philo);// 放下左右叉子（解锁）
void			take_forks(t_philo *philo);// 拿起左右叉子（加锁）
void			eat(t_philo *philo);// 吃饭（设置吃饭状态，更新时间）
void			sleeping(t_philo *philo);// 睡觉
void			thinking(t_philo *philo);// 思考

#endif
