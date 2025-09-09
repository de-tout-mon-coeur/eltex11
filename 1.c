#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>

int shops[5];
int isLoaderActive = 1;
pthread_mutex_t shop_mutex[5];

void* client_thread(void* arg)
{
	int demand = *((int*)arg);
	int buy, start;

	while(demand > 0)
	{
		start = rand() % 5;

		for (int j = 0; j < 5; j++)
		{
			int i = (start + j) % 5;
			if (pthread_mutex_trylock(&shop_mutex[i]) == 0)
			{
				if (shops[i] > 0)
				{
					if (shops[i] > demand)
						buy = demand;
					else
						buy = shops[i];

					shops[i] -= buy;
					demand -= buy;

					printf("%lu купил %d из %d, осталось %d\n", pthread_self(), buy, i, demand);
				}
				pthread_mutex_unlock(&shop_mutex[i]);
				break;
			}
		}
		sleep(2);
	}

	printf("%lu завершил покупки\n", pthread_self());
	return 0;
}

void* loader_thread(void* arg)
{
	int start;

	while(isLoaderActive)
	{
		start = rand() % 5;

		for (int j = 0; j < 5; j++)
		{
			int i = (start + j) % 5;
			if (pthread_mutex_trylock(&shop_mutex[i]) == 0)
			{
				shops[i] = shops[i] + 500;
				printf("Погрузчик добавил 500 в %d\n", i);
				pthread_mutex_unlock(&shop_mutex[i]);
				break;
			}
		}
		sleep(1);
	}
	printf("Погрузчик завершил работу\n");
	return 0;
}

int main()
{
	srand(time(NULL));

	int demands[3];

	for (int i = 0; i < 5; i++)
	{
		shops[i] = 400 + rand() % 201;
		pthread_mutex_init(&shop_mutex[i], NULL);
	}

	pthread_t clients[3];
	pthread_t loader;

	for (int i = 0; i < 3; i++)
	{
		demands[i] = 9000 + rand() % 2001;
		pthread_create(&clients[i], NULL, client_thread, &demands[i]);
		printf("Покупатель %lu с потребностью %d\n", clients[i], demands[i]);
	}
	pthread_create(&loader, NULL, loader_thread, NULL);

	for (int i = 0; i < 3; i++)
	{
		pthread_join(clients[i], NULL);
	}

	isLoaderActive = 0;
	pthread_join(loader, NULL);

	for (int i = 0; i < 5; i++)
	{
		pthread_mutex_destroy(&shop_mutex[i]);
	}

	return 0;
}