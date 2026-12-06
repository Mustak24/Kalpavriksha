#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#include "scheduler.h"
#include "inputStream.h"

#define MIN_COMMANDS_COUNT 1
#define MAX_COMMANDS_COUNT 1024

int main() {
    Scheduler* scheduler = SchedulerApi.create();
    if(scheduler == NULL) {
        printf("Failed to create scheduler\n");
        return 1;
    }

    int ignoreSleepFlag = 0;
    printf("Ignore sleep time? (1 = Yes, 0 = No): ");
    if(!InputStreamApi.readInt(&ignoreSleepFlag, 0, 1)) {
        printf("Failed to read input due to unexpectedly reached input end.");
        return 1;
    }

    scheduler->ignoreSleep = (ignoreSleepFlag != 0);

    int commandCount = 0;
    printf("Enter number of commands: ");
    if(!InputStreamApi.readInt(&commandCount, MIN_COMMANDS_COUNT, MAX_COMMANDS_COUNT)) {
        printf("Failed to read input due to unexpectedly reached input end.");
        return 1;
    }

    int readCount = 0;
    printf("Enter commands (<process-name> <id> <burst> <io_start> <io_duration> or KILL <id> <kill_time>):\n");
    while(readCount < commandCount) {
        if(SchedulerApi.handleCommand(scheduler)) {
            readCount += 1;
        } else if(feof(stdin)) {
            printf("End of input reached unexpectedly. Exiting.\n");
            return 1;
        }
    }

    while(!SchedulerApi.isComplete(scheduler)) {
        SchedulerApi.run(scheduler);
    }

    SchedulerApi.displayProcessTable(scheduler);
    SchedulerApi.destroy(&scheduler);

    printf("Scheduler terminated\n");
    return 0;
}
