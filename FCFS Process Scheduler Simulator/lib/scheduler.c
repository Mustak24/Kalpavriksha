#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <unistd.h>

#include "scheduler.h"
#include "hashMap.h"
#include "queue.h"
#include "inputStream.h"


static bool createProcessInScheduler(
    Scheduler* scheduler, 
    Process* process
) {
    if(scheduler == NULL || process == NULL) return false;

    QueueApi.enqueue(scheduler->readyQueue, &process);
    HashMapApi.put(
        scheduler->processMap, 
        process->id, 
        &scheduler->readyQueue->tail
    );

    return true;
}


static bool killProcessFromScheduler(Scheduler* scheduler, int processId) {
    if(scheduler == NULL) return false;

    if(scheduler->runningProcess != NULL && scheduler->runningProcess->id == processId) {
        Process* process = scheduler->runningProcess;
        process->state = PROCESS_STATE_TERMINATED;
        process->isProcessKilled = true;
        process->killTime = scheduler->currentTime;

        QueueApi.enqueue(scheduler->terminatedQueue, &process);
        HashMapApi.put(
            scheduler->processMap,
            processId,
            &scheduler->terminatedQueue->tail
        );

        scheduler->runningProcess = NULL;
        printf("[Tick %d] Process %d (%s) killed\n", scheduler->currentTime, process->id, process->name);
        return true;
    }

    QueueNode** nodePtr = (QueueNode**)HashMapApi.get(scheduler->processMap, processId);
    if(nodePtr == NULL || *nodePtr == NULL) {
        printf("[Tick %d] Kill failed: Process %d not found\n", scheduler->currentTime, processId);
        return false;
    }

    QueueNode* node = *nodePtr;
    Process* process = *(Process**)node->data;
    if(process == NULL) {
        printf("[Tick %d] Kill failed: Process %d not found\n", scheduler->currentTime, processId);
        return false;
    }

    if(process->state == PROCESS_STATE_TERMINATED) {
        printf("[Tick %d] Kill failed: Process %d (%s) already terminated\n", scheduler->currentTime, processId, process->name);
        return false;
    }

    if(process->state == PROCESS_STATE_READY) {
        QueueApi.remove(scheduler->readyQueue, node);
    } else if(process->state == PROCESS_STATE_WAITING) {
        QueueApi.remove(scheduler->waitingQueue, node);
    }

    process->state = PROCESS_STATE_TERMINATED;
    process->isProcessKilled = true;
    process->killTime = scheduler->currentTime;

    QueueApi.enqueue(scheduler->terminatedQueue, &process);
    HashMapApi.put(
        scheduler->processMap,
        processId,
        &scheduler->terminatedQueue->tail
    );

    printf("[Tick %d] Process %d (%s) killed\n", scheduler->currentTime, process->id, process->name);
    return true;
}


static Process* getProcessInfo(Scheduler* scheduler, int processId) {
    if(scheduler == NULL) return NULL;

    if(scheduler->runningProcess != NULL && scheduler->runningProcess->id == processId) {
        return scheduler->runningProcess;
    }

    QueueNode** nodePtr = (QueueNode**)HashMapApi.get(scheduler->processMap, processId);
    if(nodePtr == NULL || *nodePtr == NULL) return NULL;

    return *(Process**)((*nodePtr)->data);
}


static bool handleCommandInScheduler(Scheduler* scheduler) {
    if(scheduler == NULL) return false;
    
    char* line = InputStreamApi.readLine(MAX_INPUT_LENGTH);
    if(line == NULL) return false;

    Command command;
    memset(&command, 0, sizeof(Command));

    if(InputStreamApi.parseProcessCreateCommand(
        line,
        command.create.processName,
        &command.create.processId,
        &command.create.burstTime,
        &command.create.IOStartTime,
        &command.create.IODuration
    )) {
        command.name = COMMAND_create;
        command.executeTime = 0;
        QueueApi.enqueue(scheduler->commandQueue, &command);
        free(line);
        return true;
    }

    if(InputStreamApi.parseProcessKillCommand(
        line,
        &command.kill.processId,
        &command.kill.killTime
    )) {
        command.name = COMMAND_kill;
        command.executeTime = command.kill.killTime;
        QueueApi.enqueue(scheduler->commandQueue, &command);
        free(line);
        return true;
    }

    printf("Invalid command\n");
    free(line);

    return false;
}


static void createProcessFromCommand(Scheduler* scheduler, Command* command) {
    Process* process = (Process*)malloc(sizeof(Process));
    if(process == NULL) return;

    memcpy(process, &(Process){
        .id = command->create.processId,
        .burstTime = command->create.burstTime,
        .IOStartTime = command->create.IOStartTime,
        .IODuration = command->create.IODuration,
        .arrivalTime = scheduler->currentTime,
        .progress = 0,
        .IORemainingTime = 0,
        .turnaroundTime = 0,
        .killTime = 0,
        .isProcessKilled = false,
        .state = PROCESS_STATE_READY
    }, sizeof(Process));

    strncpy(process->name, command->create.processName, PROCESS_NAME_MAX_LENGTH - 1);
    process->name[PROCESS_NAME_MAX_LENGTH - 1] = '\0';
    createProcessInScheduler(scheduler, process);
    printf("[Tick %d] Process %d (%s) created\n", scheduler->currentTime, process->id, process->name);
}


static void handleCommands(Scheduler* scheduler) {
    QueueNode* node = scheduler->commandQueue->head;

    while(node != NULL) {
        QueueNode* next = node->next;
        Command* command = (Command*)node->data;

        if(command->executeTime <= scheduler->currentTime) {
            if(command->name == COMMAND_create) {
                createProcessFromCommand(scheduler, command);
            } else if(command->name == COMMAND_kill) {
                killProcessFromScheduler(scheduler, command->kill.processId);
            }

            QueueApi.remove(scheduler->commandQueue, node);
        }

        node = next;
    }
}


static void handleWaitingProcesses(Scheduler* scheduler) {
    QueueNode* node = scheduler->waitingQueue->head;

    while(node != NULL) {
        QueueNode* next = node->next;
        Process* process = *(Process**)node->data;
        process->IORemainingTime -= 1;

        if(process->IORemainingTime <= 0) {
            QueueApi.remove(scheduler->waitingQueue, node);
            process->state = PROCESS_STATE_READY;
            QueueApi.enqueue(scheduler->readyQueue, &process);
            HashMapApi.put(
                scheduler->processMap,
                process->id,
                &scheduler->readyQueue->tail
            );
            printf("[Tick %d] Process %d (%s) completed I/O -> Ready\n", scheduler->currentTime, process->id, process->name);
        }

        node = next;
    }
}


static void handleProcesses(Scheduler* scheduler) {
    if(scheduler->runningProcess == NULL && scheduler->readyQueue->length > 0) {
        Process** nextProcess = (Process**)QueueApi.dequeue(scheduler->readyQueue);
        if(nextProcess != NULL) {
            scheduler->runningProcess = *nextProcess;
            free(nextProcess);
            scheduler->runningProcess->state = PROCESS_STATE_RUNNING;
        }
    }

    if(scheduler->runningProcess != NULL) {
        Process* process = scheduler->runningProcess;
        process->progress += 1;
        printf(
            "[Tick %d] Running PID %d (%s) [%d/%d]\n",
            scheduler->currentTime,
            process->id,
            process->name,
            process->progress,
            process->burstTime
        );
    } else {
        printf("[Tick %d] CPU Idle\n", scheduler->currentTime);
    }

    handleWaitingProcesses(scheduler);

    if(scheduler->runningProcess != NULL) {
        Process* process = scheduler->runningProcess;

        if(process->progress >= process->burstTime) {
            process->state = PROCESS_STATE_TERMINATED;
            process->turnaroundTime = (scheduler->currentTime + 1) - process->arrivalTime;
            QueueApi.enqueue(scheduler->terminatedQueue, &process);
            HashMapApi.put(
                scheduler->processMap,
                process->id,
                &scheduler->terminatedQueue->tail
            );
            scheduler->runningProcess = NULL;
            printf("[Tick %d] Process %d (%s) terminated\n", scheduler->currentTime, process->id, process->name);
        } else if(
            process->IOStartTime > 0 &&
            process->IODuration > 0 &&
            process->progress == process->IOStartTime
        ) {
            process->state = PROCESS_STATE_WAITING;
            process->IORemainingTime = process->IODuration;
            QueueApi.enqueue(scheduler->waitingQueue, &process);
            HashMapApi.put(
                scheduler->processMap,
                process->id,
                &scheduler->waitingQueue->tail
            );
            scheduler->runningProcess = NULL;
            printf("[Tick %d] Process %d (%s) started I/O (%d ticks)\n", scheduler->currentTime, process->id, process->name, process->IODuration);
        }
    }
}


static void displayProcessTableOfScheduler(Scheduler* scheduler) {
    if(scheduler == NULL) return;

    const int columnsWidth[] = {-8, -16, -8, -8, -16, -12, -10};

    printf("\nPROCESS SUMMARY\n");
    for(int i = 0; i < 43; i++) {
        printf("--");
    }

    printf(
        "\n|%*s|%*s|%*s|%*s|%*s|%*s|%*s|\n",
        columnsWidth[0], "PID",
        columnsWidth[1], "Name",
        columnsWidth[2], "CPU",
        columnsWidth[3], "IO",
        columnsWidth[4], "Status",
        columnsWidth[5], "Turnaround",
        columnsWidth[6], "Waiting"
    );

    for(int i = 0; i < 43; i++) {
        printf("--");
    }
    printf("\n");

    QueueNode* node = scheduler->terminatedQueue->head;
    while(node != NULL) {
        Process* process = *(Process**)node->data;
        char statusBuffer[32];
        char turnaroundBuffer[16];
        char waitingBuffer[16];

        if(process->isProcessKilled) {
            snprintf(statusBuffer, sizeof(statusBuffer), "KILLED at %d", process->killTime);
            snprintf(turnaroundBuffer, sizeof(turnaroundBuffer), "-");
            snprintf(waitingBuffer, sizeof(waitingBuffer), "-");
        } else {
            snprintf(statusBuffer, sizeof(statusBuffer), "OK");
            snprintf(turnaroundBuffer, sizeof(turnaroundBuffer), "%d", process->turnaroundTime);
            snprintf(waitingBuffer, sizeof(waitingBuffer), "%d", process->turnaroundTime - process->burstTime);
        }

        printf(
            "|%*d|%*s|%*d|%*d|%*s|%*s|%*s|\n",
            columnsWidth[0], process->id,
            columnsWidth[1], process->name,
            columnsWidth[2], process->burstTime,
            columnsWidth[3], process->IODuration,
            columnsWidth[4], statusBuffer,
            columnsWidth[5], turnaroundBuffer,
            columnsWidth[6], waitingBuffer
        );

        node = node->next;
    }

    for(int i = 0; i < 43; i++) {
        printf("--");
    }
    printf("\n\n");
}


static bool isSchedulerComplete(Scheduler* scheduler) {
    if(scheduler == NULL) return true;

    return (
        scheduler->commandQueue->length == 0 &&
        scheduler->runningProcess == NULL &&
        scheduler->readyQueue->length == 0 &&
        scheduler->waitingQueue->length == 0
    );
}


static void runScheduler(Scheduler* scheduler) {
    if(scheduler == NULL) return;

    handleCommands(scheduler);
    handleProcesses(scheduler);
    scheduler->currentTime += 1;
    if(!scheduler->ignoreSleep) {
        sleep(1);
    }
}


static Scheduler* createScheduler() {
    Scheduler* scheduler = (Scheduler*)calloc(1, sizeof(Scheduler));
    if(scheduler == NULL) return NULL;

    scheduler->processMap = HashMapApi.create(HASHMAP_DEFAULT_BUCKETS_COUNT, sizeof(QueueNode*));
    scheduler->readyQueue = QueueApi.create(sizeof(Process*));
    scheduler->waitingQueue = QueueApi.create(sizeof(Process*));
    scheduler->terminatedQueue = QueueApi.create(sizeof(Process*));
    scheduler->commandQueue = QueueApi.create(sizeof(Command));

    if(
        scheduler->processMap == NULL ||
        scheduler->readyQueue == NULL ||
        scheduler->waitingQueue == NULL ||
        scheduler->terminatedQueue == NULL ||
        scheduler->commandQueue == NULL
    ) {
        HashMapApi.destroy(&(scheduler->processMap));
        QueueApi.destroy(&(scheduler->readyQueue));
        QueueApi.destroy(&(scheduler->waitingQueue));
        QueueApi.destroy(&(scheduler->terminatedQueue));
        QueueApi.destroy(&(scheduler->commandQueue));
        free(scheduler);

        return NULL;
    }

    return scheduler;
}


static void freeQueueProcesses(Queue* queue) {
    if(queue == NULL) return;

    QueueNode* node = queue->head;
    while(node != NULL) {
        Process* process = *(Process**)node->data;
        free(process);
        node = node->next;
    }
}


static void destroyScheduler(Scheduler** scheduler) {
    if(scheduler == NULL || *scheduler == NULL) return;

    free((*scheduler)->runningProcess);
    freeQueueProcesses((*scheduler)->readyQueue);
    freeQueueProcesses((*scheduler)->waitingQueue);
    freeQueueProcesses((*scheduler)->terminatedQueue);

    HashMapApi.destroy(&((*scheduler)->processMap));
    QueueApi.destroy(&((*scheduler)->readyQueue));
    QueueApi.destroy(&((*scheduler)->waitingQueue));
    QueueApi.destroy(&((*scheduler)->terminatedQueue));
    QueueApi.destroy(&((*scheduler)->commandQueue));
    free(*scheduler);

    *scheduler = NULL;
}


const SchedulerNamespace SchedulerApi = {
    .create = createScheduler,
    .destroy = destroyScheduler,
    .addProcess = createProcessInScheduler,
    .removeProcess = killProcessFromScheduler,
    .getProcess = getProcessInfo,
    .handleCommand = handleCommandInScheduler,
    .isComplete = isSchedulerComplete,
    .displayProcessTable = displayProcessTableOfScheduler,
    .run = runScheduler
};
