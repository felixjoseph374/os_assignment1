#include <stdio.h>
#include <string.h>

struct Process {
    char pid[5];
    int at, bt, pr;
    int wt, tat, ct;
    int completed;
};

int main() {
    int n, i, time = 0, completed = 0, min_pr, idx;
    float avg_wt = 0, avg_tat = 0;

    struct Process p[20];

    scanf("%d", &n);

    for(i = 0; i < n; i++) {
        scanf("%s %d %d %d", p[i].pid, &p[i].at, &p[i].bt, &p[i].pr);
        p[i].completed = 0;
    }

    while(completed < n) {
        min_pr = 9999;
        idx = -1;

        for(i = 0; i < n; i++) {
            if(p[i].at <= time && p[i].completed == 0) {
                if(p[i].pr < min_pr) {
                    min_pr = p[i].pr;
                    idx = i;
                }
            }
        }

        if(idx != -1) {
            time += p[idx].bt;
            p[idx].ct = time;
            p[idx].tat = p[idx].ct - p[idx].at;
            p[idx].wt = p[idx].tat - p[idx].bt;
            p[idx].completed = 1;
            completed++;
        } else {
            time++;
        }
    }

    printf("Waiting Time:\n");
    for(i = 0; i < n; i++) {
        printf("%s %d\n", p[i].pid, p[i].wt);
        avg_wt += p[i].wt;
    }

    printf("Turnaround Time:\n");
    for(i = 0; i < n; i++) {
        printf("%s %d\n", p[i].pid, p[i].tat);
        avg_tat += p[i].tat;
    }

    printf("Average Waiting Time: %.2f\n", avg_wt/n);
    printf("Average Turnaround Time: %.2f\n", avg_tat/n);

    return 0;
}
