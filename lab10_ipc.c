/*
* File: lab10_ipc.c
* Author: Ian Booth
* Date: 2026/03/10
* Description: This program demonstrates inter-process
* communication using an unnamed pipe and two threads.
* The first thread simulates a data acquisition system
* by generating 500 random integers from 1 to 10000
* and sending them through the pipe. The second thread
* reads the values, divides each by 1000 to create a
* decimal value, then calculates and prints the mean
* and standard deviation of the sample set.
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <math.h>
#include <time.h>

#define SAMPLES 500
#define MIN_VALUE 1
#define MAX_VALUE 10000

int pipefd[2];

/*
* Description: Generates 500 random integers from 1 to
* 10000 and writes them to the pipe.
* @param arg: unused thread parameter
* @return: returns NULL when the thread finishes
* side effects: writes integer data into the pipe
*/
void* producer(void* arg)
{
    int i;
    int value;

    (void)arg;

    for(i = 0; i < SAMPLES; i++)
    {
        value = (rand() % MAX_VALUE) + MIN_VALUE;
        write(pipefd[1], &value, sizeof(value));
    }

    close(pipefd[1]);

    pthread_exit(NULL);
}

/*
* Description: Reads 500 integers from the pipe, converts
* each sample into a decimal value by dividing by 1000,
* then calculates and prints the mean and standard
* deviation.
* @param arg: unused thread parameter
* @return: returns NULL when the thread finishes
* side effects: reads data from the pipe and prints results
*/
void* consumer(void* arg)
{
    int i;
    int value;
    double samples[SAMPLES];
    double sum;
    double mean;
    double varianceSum;
    double stddev;

    (void)arg;

    sum = 0.0;
    varianceSum = 0.0;

    for(i = 0; i < SAMPLES; i++)
    {
        read(pipefd[0], &value, sizeof(value));
        samples[i] = value / 1000.0;
        sum += samples[i];
    }

    close(pipefd[0]);

    mean = sum / SAMPLES;

    for(i = 0; i < SAMPLES; i++)
    {
        varianceSum += pow(samples[i] - mean, 2);
    }

    stddev = sqrt(varianceSum / (SAMPLES - 1));

    printf("Mean: %.6f\n", mean);
    printf("Standard Deviation: %.6f\n", stddev);

    pthread_exit(NULL);
}

/*
* Description: Creates the unnamed pipe, starts the producer
* and consumer threads, waits for both to finish, and then
* ends the program.
* @param none
* @return: returns 0 when the program completes
* side effects: creates threads and uses pipe-based IPC
*/
int main(void)
{
    pthread_t thread1;
    pthread_t thread2;

    srand((unsigned int)time(NULL));

    if(pipe(pipefd) == -1)
    {
        perror("pipe");
        return 1;
    }

    if(pthread_create(&thread1, NULL, producer, NULL) != 0)
    {
        perror("pthread_create");
        return 1;
    }

    if(pthread_create(&thread2, NULL, consumer, NULL) != 0)
    {
        perror("pthread_create");
        return 1;
    }

    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);

    return 0;
}
