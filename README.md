# philo

Le problème des philosophes, en C avec des threads POSIX et des mutex (projet 42).

## Principe
- Un thread par philosophe, un mutex par fourchette
- Un thread de surveillance vérifie en continu qu'aucun philosophe ne dépasse `time_to_die`
- Pour éviter l'interblocage, les philosophes pairs et impairs ne prennent pas leurs fourchettes dans le même ordre
- Les affichages sont protégés par un mutex et s'arrêtent dès qu'un philosophe meurt
- Cas particulier géré : un seul philosophe

## Utilisation
```bash
cd philo-code && make
./philo nb_philos time_to_die time_to_eat time_to_sleep [nb_repas]
./philo 5 800 200 200
```

Le dossier `philo-commentaire/` contient la même version avec mes notes de travail en commentaire.
