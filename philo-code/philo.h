/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xzhen <xzhen@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/19 01:12:00 by xzhen             #+#    #+#             */
/*   Updated: 2025/10/19 01:12:03 by xzhen            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <stdio.h>
# include <sys/time.h>
# include <stdlib.h>
# include <pthread.h>
# include <unistd.h>

# define RED "\033[1;31m"
# define RESET "\033[1m"

typedef struct s_data	t_data;

typedef struct s_philo
{
	pthread_t		thread;
	pthread_mutex_t	*r_fork;
	pthread_mutex_t	*l_fork;
	pthread_mutex_t	eat_lock;
	int				id;
	int				eating;
	int				meals_eaten;
	long long		last_meal;
	int				death;
	int				full;
	struct s_data	*data;
}	t_philo;

typedef struct s_data
{
	int				death_flag;
	int				number_of_philosophers;
	long long		start_time;
	int				time_to_die;
	int				time_to_eat;
	int				time_to_sleep;
	int				tte;
	int				time_to_think;
	pthread_mutex_t	thread_lock;
	pthread_mutex_t	*forks;
	pthread_mutex_t	print_lock;
	pthread_t		monitor;
	t_philo			*philo;
}	t_data;

//utils
int				ft_atoi(char *str);
int				ft_isdigit(int c);
int				is_num(char **av);
int				ft_strlen(char *str);
void			ft_free(t_data *data, int n);

//time
long long int	get_time(void);
void			ft_usleep(long nb, t_philo *philo);

//init
int				ft_allocate(t_data *data);
int				data_init(t_data *data, int ac, char **av);
int				philo_init(t_data *data);
int				thread_init(t_data *data);
void			forks_init(t_data *data);

//main
void			*routine(void *arg);
void			ft_print_messsage(t_philo *philo, char *str);

//monitoring
void			*monitoring(void *arg);
int				check_death(t_philo *philo, int *all_full, int *i);
void			check_full(int *all_full, int *i, t_data *data);

//actions
void			put_forks_down(t_philo *philo);
void			take_forks(t_philo *philo);
void			eat(t_philo *philo);
void			sleeping(t_philo *philo);
void			thinking(t_philo *philo);

#endif
