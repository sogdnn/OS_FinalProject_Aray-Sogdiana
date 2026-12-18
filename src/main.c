#include <stdio.h>
#include <stdint.h>
#include "FreeRTOS.h"
#include "task.h"

#define RELEASES_PER_TASK 100
#define RUN_REPETITIONS   3

typedef struct {
    const char *name;
    TickType_t period;
    UBaseType_t priority;
    uint32_t workload_cycles;
} TaskSpec;

static void executeBoundedWorkload(uint32_t cycles) {
    volatile uint32_t acc = 0;
    for (uint32_t i = 0; i < cycles; i++) {
        acc += (i & 1u) ? 3u : 1u;
    }
}

static void vPeriodicWorker(void *pvParameters) {
    const TaskSpec *spec = (const TaskSpec *)pvParameters;
    TickType_t xLastWake = xTaskGetTickCount();

    for (int run = 1; run <= RUN_REPETITIONS; run++) {
        for (int k = 0; k < RELEASES_PER_TASK; k++) {
            TickType_t tRelease = xLastWake;
            TickType_t tStart = xTaskGetTickCount();

            executeBoundedWorkload(spec->workload_cycles);

            TickType_t tFinish = xTaskGetTickCount();
            TickType_t response = tFinish - tRelease;
            int deadline_miss = (response > spec->period) ? 1 : 0;

            printf("%s,run=%d,k=%d,rel=%lu,start=%lu,fin=%lu,R=%lu,miss=%d\n",
                   spec->name, run, k,
                   (unsigned long)tRelease,
                   (unsigned long)tStart,
                   (unsigned long)tFinish,
                   (unsigned long)response,
                   deadline_miss);

            vTaskDelayUntil(&xLastWake, spec->period);
        }
    }
    vTaskDelete(NULL);
}

int main(void) {
    static const TaskSpec tasks[3] = {
        { "Task1_50t",  50,  tskIDLE_PRIORITY + 3, 40000u },
        { "Task2_100t", 100, tskIDLE_PRIORITY + 2, 80000u },
        { "Task3_200t", 200, tskIDLE_PRIORITY + 1, 160000u }
    };

    printf("task,run,k,rel,start,fin,R,miss\n");
    for (int i = 0; i < 3; i++) {
        xTaskCreate(vPeriodicWorker, tasks[i].name, 1024, (void *)&tasks[i], tasks[i].priority, NULL);
    }
    vTaskStartScheduler();
    return 0;
}
