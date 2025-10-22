#include <stdio.h>

struct process {
    int pid;
    int arrival_time;
    int burst_time;
    int turnaround_time;
    int waiting_time;
    int response_time;
};

void sort_by_arrival(struct process p[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (p[j].arrival_time > p[j + 1].arrival_time) {
                struct process temp = p[j];
                p[j] = p[j + 1];
                p[j + 1] = temp;
            }
        }
    }
}

void fcfs(struct process p[], int n) {
    sort_by_arrival(p, n);
    int time = 0;
    float total_wt = 0, total_tat = 0, total_rt = 0;

    printf("\nfcfs scheduling\n");
    printf("gantt chart: ");
    for (int i = 0; i < n; i++) {
        if (time < p[i].arrival_time) time = p[i].arrival_time;
        printf("| p%d ", p[i].pid);
        time += p[i].burst_time;
    }
    printf("|\n");

    time = 0;
    for (int i = 0; i < n; i++) {
        if (time < p[i].arrival_time) time = p[i].arrival_time;
        p[i].waiting_time = time - p[i].arrival_time;
        p[i].response_time = p[i].waiting_time;
        p[i].turnaround_time = p[i].waiting_time + p[i].burst_time;
        time += p[i].burst_time;

        total_wt += p[i].waiting_time;
        total_tat += p[i].turnaround_time;
        total_rt += p[i].response_time;
    }

    printf("pid\tat\tbt\twt\ttat\trt\n");
    for (int i = 0; i < n; i++) {
        printf("%d\t%d\t%d\t%d\t%d\t%d\n", p[i].pid, p[i].arrival_time,
               p[i].burst_time, p[i].waiting_time,
               p[i].turnaround_time, p[i].response_time);
    }

    printf("avg wt: %.2f\n", total_wt / n);
    printf("avg tat: %.2f\n", total_tat / n);
    printf("avg rt: %.2f\n", total_rt / n);
}

void sjf(struct process p[], int n) {
    struct process temp[n];
    for (int i = 0; i < n; i++) temp[i] = p[i];

    int done[n];
    for (int i = 0; i < n; i++) done[i] = 0;

    int time = 0, finished = 0;
    float total_wt = 0, total_tat = 0, total_rt = 0;

    printf("\nsjf scheduling\n");
    printf("gantt chart: ");

    while (finished < n) {
        int idx = -1;
        int min_burst = 99999;
        for (int i = 0; i < n; i++) {
            if (!done[i] && temp[i].arrival_time <= time) {
                if (temp[i].burst_time < min_burst ||
                   (temp[i].burst_time == min_burst && temp[i].arrival_time < temp[idx].arrival_time)) {
                    min_burst = temp[i].burst_time;
                    idx = i;
                }
            }
        }

        if (idx == -1) {
            time++;
            continue;
        }

        printf("| p%d ", temp[idx].pid);
        temp[idx].waiting_time = time - temp[idx].arrival_time;
        temp[idx].response_time = temp[idx].waiting_time;
        time += temp[idx].burst_time;
        temp[idx].turnaround_time = time - temp[idx].arrival_time;

        total_wt += temp[idx].waiting_time;
        total_tat += temp[idx].turnaround_time;
        total_rt += temp[idx].response_time;

        done[idx] = 1;
        finished++;
    }
    printf("|\n");

    printf("pid\tat\tbt\twt\ttat\trt\n");
    for (int i = 0; i < n; i++) {
        printf("%d\t%d\t%d\t%d\t%d\t%d\n", temp[i].pid, temp[i].arrival_time,
               temp[i].burst_time, temp[i].waiting_time,
               temp[i].turnaround_time, temp[i].response_time);
    }

    printf("avg wt: %.2f\n", total_wt / n);
    printf("avg tat: %.2f\n", total_tat / n);
    printf("avg rt: %.2f\n", total_rt / n);
}

int main() {
    int n;
    printf("enter number of processes: ");
    scanf("%d", &n);

    struct process p[n];
    for (int i = 0; i < n; i++) {
        p[i].pid = i + 1;
        printf("enter arrival and burst time for process %d: ", i + 1);
        scanf("%d %d", &p[i].arrival_time, &p[i].burst_time);
    }

    fcfs(p, n);
    sjf(p, n);

    return 0;
}
