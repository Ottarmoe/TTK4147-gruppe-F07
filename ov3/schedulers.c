#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <stdbool.h>
#include <string.h>
#include "scheduling.h"
#include "schedulers.h"

//scp student@10.42.0.170:group07/ov3/log_XX.txt ~/"santtid F07/TTK4147-gruppe-F07/ov3"
//python3 plot.py --log log_XX.txt

void set_task_state(struct Task *task, enum taskState taskNewState)
{
    pthread_mutex_lock(&taskStateMutex);
    task->state = taskNewState;
    pthread_mutex_unlock(&taskStateMutex);
}

void wait_for_rescheduling(int quantum, struct Task *task)
{
    int startTime;
    int waitTime;

    pthread_mutex_lock(&timeMutex);
    startTime = globalTime;
    pthread_mutex_unlock(&timeMutex);

    do
    {
        pthread_mutex_lock(&timeMutex);
        pthread_cond_wait(&timeCond, &timeMutex);
        waitTime = globalTime - startTime;
        pthread_mutex_unlock(&timeMutex);
    } while (task->state != finished && waitTime < quantum);

    usleep(timeUnitUs / 100);
}

void round_robin(struct Task **tasks, int taskCount, int timeout, int quantum)
{
    int taskIndex = 0;

    do
    {
        // Skip finished tasks or those that have not arrived yet
        if (tasks[taskIndex]->state == finished || tasks[taskIndex]->arrivalTime > globalTime)
        {
            taskIndex = (taskIndex + 1) % taskCount;
            continue;
        }

        // Set the task state to running
        if (tasks[taskIndex]->startTime == -1)
            tasks[taskIndex]->startTime = globalTime;
        set_task_state(tasks[taskIndex], running);

        // Wait for the quantum interval
        wait_for_rescheduling(quantum, tasks[taskIndex]);

        //  Check if the task is finished
        if (tasks[taskIndex]->state == finished)
        {
        }
        else
        {
            set_task_state(tasks[taskIndex], preempted);
        }

        // Find the next task to run
        taskIndex = (taskIndex + 1) % taskCount;

    } while (globalTime < timeout);
}

// Implement your schedulers here!
void first_come_first_served(struct Task **tasks, int taskCount, int timeout)
{
     int taskIndex = 0;

    do
    {
        int foundValidTasks = 0;
        for(int i = 0; i<taskCount; ++i){
            if (tasks[i]->state != finished && tasks[i]->arrivalTime <= globalTime){
                foundValidTasks++;
                if(foundValidTasks == 1 || tasks[i]->arrivalTime < tasks[taskIndex]->arrivalTime){
                    taskIndex = i;
                }
            }
        }
        if(foundValidTasks == 0) continue;


        // Set the task state to running
        if (tasks[taskIndex]->startTime == -1)
            tasks[taskIndex]->startTime = globalTime;
        set_task_state(tasks[taskIndex], running);

        do{
            wait_for_rescheduling(100000000, tasks[taskIndex]);
        }while(tasks[taskIndex]->state != finished);

    } while (globalTime < timeout);
}
void shortest_process_next(struct Task **tasks, int taskCount, int timeout)
{
    int taskIndex = 0;

    do
    {
        int foundValidTasks = 0;
        for(int i = 0; i<taskCount; ++i){
            if (tasks[i]->state != finished && tasks[i]->arrivalTime <= globalTime){
                foundValidTasks++;
                if(foundValidTasks == 1 || tasks[i]->totalRuntime < tasks[taskIndex]->totalRuntime){
                    taskIndex = i;
                }
            }
        }
        if(foundValidTasks == 0) continue;


        // Set the task state to running
        if (tasks[taskIndex]->startTime == -1)
            tasks[taskIndex]->startTime = globalTime;
        set_task_state(tasks[taskIndex], running);

        do{
            wait_for_rescheduling(100000000, tasks[taskIndex]);
        }while(tasks[taskIndex]->state != finished);

    } while (globalTime < timeout);
}

float responseRatio(struct Task* task){
    float ratio = (float)(globalTime - task->arrivalTime + task->totalRuntime)/(float)(task->totalRuntime);
    return ratio;
}

void highest_response_ratio_next(struct Task **tasks, int taskCount, int timeout)
{
    int taskIndex = 0;

    do
    {
        int foundValidTasks = 0;
        for(int i = 0; i<taskCount; ++i){
            if (tasks[i]->state != finished && tasks[i]->arrivalTime <= globalTime){
                foundValidTasks++;
                if(foundValidTasks == 1 || responseRatio(tasks[i]) > responseRatio(tasks[taskIndex])){
                    taskIndex = i;
                }
            }
        }
        if(foundValidTasks == 0) continue;


        // Set the task state to running
        if (tasks[taskIndex]->startTime == -1)
            tasks[taskIndex]->startTime = globalTime;
        set_task_state(tasks[taskIndex], running);

        do{
            wait_for_rescheduling(100000000, tasks[taskIndex]);
        }while(tasks[taskIndex]->state != finished);

    } while (globalTime < timeout);
}
int remainingRunTime(struct Task* task){
    return task->totalRuntime-task->currentRuntime;
}
void shortest_remaining_time(struct Task **tasks, int taskCount, int timeout, int quantum)
{
    int taskIndex = 0;

    do
    {
        int foundValidTasks = 0;
        for(int i = 0; i<taskCount; ++i){
            if (tasks[i]->state != finished && tasks[i]->arrivalTime <= globalTime){
                foundValidTasks++;
                if(foundValidTasks == 1 || remainingRunTime(tasks[i]) < remainingRunTime(tasks[taskIndex])){
                    taskIndex = i;
                }
            }
        }
        if(foundValidTasks == 0) continue;

        // Set the task state to running
        if (tasks[taskIndex]->startTime == -1)
            tasks[taskIndex]->startTime = globalTime;
        set_task_state(tasks[taskIndex], running);

        // Wait for the quantum interval
        wait_for_rescheduling(quantum, tasks[taskIndex]);

        //  Check if the task is finished
        if (tasks[taskIndex]->state == finished)
        {
        }
        else
        {
            set_task_state(tasks[taskIndex], preempted);
        }

    } while (globalTime < timeout);
}
void feedback(struct Task **tasks, int taskCount, int timeout, int quantum)
{
    int taskIndex = 0;
    int interruptionCount[taskCount];
    for(int i = 0; i<taskCount; ++i) interruptionCount[i] = 0;

    do
    {
        int foundValidTasks = 0;
        for(int i = 0; i<taskCount; ++i){
            if (tasks[i]->state != finished && tasks[i]->arrivalTime <= globalTime){
                foundValidTasks++;
                if(foundValidTasks == 1 || interruptionCount[i] < interruptionCount[taskIndex]){
                    taskIndex = i;
                }
            }
        }
        if(foundValidTasks == 0) continue;

        // Set the task state to running
        if (tasks[taskIndex]->startTime == -1)
            tasks[taskIndex]->startTime = globalTime;
        set_task_state(tasks[taskIndex], running);

        // Wait for the quantum interval
        wait_for_rescheduling(quantum, tasks[taskIndex]);

        //  Check if the task is finished
        if (tasks[taskIndex]->state == finished)
        {
        }
        else
        {
            set_task_state(tasks[taskIndex], preempted);
            interruptionCount[taskIndex]++;
        }

    } while (globalTime < timeout);
}
