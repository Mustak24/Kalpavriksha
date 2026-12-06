#ifndef SCHEDULER_H
#define SCHEDULER_H

#include "hashMap.h"
#include "queue.h"

#define PROCESS_NAME_MAX_LENGTH 32

typedef enum ProcessState {
    PROCESS_STATE_READY = 1,
    PROCESS_STATE_RUNNING,
    PROCESS_STATE_WAITING,
    PROCESS_STATE_TERMINATED
} ProcessState;

typedef struct Process {
    const int id;
    char name[PROCESS_NAME_MAX_LENGTH];
    const int burstTime;
    const int IOStartTime;
    const int IODuration;
    const int arrivalTime;
    int progress;
    int IORemainingTime;
    int turnaroundTime;
    int killTime;
    bool isProcessKilled;
    ProcessState state;
} Process;


typedef enum CommandName {
    COMMAND_create = 1,
    COMMAND_kill
} CommandName;

typedef struct Command {
    CommandName name;
    int executeTime;
    
    union {
        struct {
            char processName[PROCESS_NAME_MAX_LENGTH];
            int processId;
            int burstTime;
            int IOStartTime;
            int IODuration;
        } create;

        struct {
            int processId;
            int killTime;
        } kill;
    };
} Command;


typedef struct Scheduler {
    HashMap* processMap;
    
    Queue* readyQueue;
    Queue* waitingQueue;
    Queue* terminatedQueue;
    
    Queue* commandQueue;
    Process* runningProcess;
    int currentTime;
    bool ignoreSleep;
} Scheduler;


typedef struct SchedulerNamespace {
    Scheduler* (*create)();
    void (*destroy)(Scheduler** scheduler);

    bool (*addProcess)(Scheduler* scheduler, Process* process);
    bool (*removeProcess)(Scheduler* scheduler, int processId);
    Process* (*getProcess)(Scheduler* scheduler, int processId);

    bool (*handleCommand)(Scheduler* scheduler);
    bool (*isComplete)(Scheduler* scheduler);
    void (*displayProcessTable)(Scheduler* scheduler);
    void (*run)(Scheduler* scheduler);
} SchedulerNamespace;


extern const SchedulerNamespace SchedulerApi;

#endif