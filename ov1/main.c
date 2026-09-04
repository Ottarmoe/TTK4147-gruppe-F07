#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <sys/times.h>
#include <stdint.h>
//#include <x86intrin.h>
#include <string.h>
#include <sched.h>


uint64_t rdtsc(void){
    //return __rdtsc();
    uint64_t val;
    asm volatile("isb; mrs %0, cntvct_el0; isb; " : "=r"(val) :: "memory"); 
    // You can check the current CPU frequency with $sudo dmesg | grep MHz
    return val;
}

struct timespec timespec_normalized(time_t sec, long nsec){
    while(nsec >= 1000000000){
        nsec -= 1000000000;
        ++sec;
    }
    while(nsec < 0){
        nsec += 1000000000;
        --sec;
    }
    return (struct timespec){sec, nsec};
}

struct timespec timespec_sub(struct timespec lhs, struct timespec rhs){
    return timespec_normalized(lhs.tv_sec - rhs.tv_sec, lhs.tv_nsec - rhs.tv_nsec);
}

struct timespec timespec_add(struct timespec lhs, struct timespec rhs){
    return timespec_normalized(lhs.tv_sec + rhs.tv_sec, lhs.tv_nsec + rhs.tv_nsec);
}

int timespec_cmp(struct timespec lhs, struct timespec rhs){
    if (lhs.tv_sec < rhs.tv_sec)
        return -1;
    if (lhs.tv_sec > rhs.tv_sec)
        return 1;
    return lhs.tv_nsec - rhs.tv_nsec;
}

void busy_wait(struct timespec t){
    struct timespec now;
    clock_gettime(CLOCK_MONOTONIC, &now);
    struct timespec then = timespec_add(now, t);
    
    while(timespec_cmp(now, then) < 0){
        for(int i = 0; i < 10000; i++){}
        clock_gettime(CLOCK_MONOTONIC, &now);
    }
}
void busy_wait_times(struct timespec t){
    struct tms buf;
    times(&buf);
    struct timespec now = timespec_normalized(0, (buf.tms_utime+buf.tms_stime) * 10000000);
    struct timespec then = timespec_add(now, t);
    
    while(timespec_cmp(now, then) < 0){
        times(&buf);
        now = timespec_normalized(0, (buf.tms_utime+buf.tms_stime) * 10000000);
    }
}
void busy_wait_rdtsc(struct timespec t){
    struct timespec now = timespec_normalized(0, rdtsc()* 1000/(2400));
    struct timespec then = timespec_add(now, t);
    
    while(timespec_cmp(now, then) < 0){
        for(int i = 0; i < 10000; i++){}
        now = timespec_normalized(0, rdtsc()* 1000/(2400));
    }
}
uint64_t measure_latency_of_timer(int timer){
    struct timespec buf;
    struct tms buf1;
    struct timespec start, end;
    const unsigned int numIterations = 100000000;
    clock_gettime(CLOCK_MONOTONIC, &start);
    switch(timer){
        case 0:
            for(int i = 0; i < numIterations; ++i)rdtsc();
            break;
        case 1:
            for(int i = 0; i < numIterations; ++i)clock_gettime(CLOCK_MONOTONIC, &buf);
            break;
        case 2:
            for(int i = 0; i < numIterations; ++i)times(&buf1);
            break;
    }
    clock_gettime(CLOCK_MONOTONIC, &end);
    return (end.tv_sec - start.tv_sec)*1000000000/numIterations + (end.tv_nsec - start.tv_nsec)/numIterations;

    //latency of rdtsc is approx 7ns, clock_gettime approx 10ns, times approx 107ns, all these increase if the number of iterations is low
}

void make_histogram_of_latency(int timer){
    int ns_max = 50;
    int histogram[ns_max];
    memset(histogram, 0, sizeof(int)*ns_max);

    for(int i = 0; i < 10*1000*1000; i++){
        struct timespec tscA, tscB;
        struct tms tmsA, tmsB;
        uint64_t uintA, uintB;
        int ns;
        switch(timer){
            case 0:
                uintA = rdtsc();
                uintB = rdtsc();
                ns = (uintB-uintA)*1000000000/54000000;
                break;
            case 1:
                clock_gettime(CLOCK_MONOTONIC, &tscA);
                clock_gettime(CLOCK_MONOTONIC, &tscB);
                ns = tscB.tv_nsec - tscA.tv_nsec;
                break;
            case 2:
                times(&tmsA);
                times(&tmsB);
                ns = (tmsB.tms_utime+tmsB.tms_stime-tmsA.tms_utime-tmsA.tms_stime) * 10000000;
                break;
            case 3:
                uintA = rdtsc();
                uintB = rdtsc();
                ns = (uintB-uintA)*10/24;
                break;

        }
        
        if(ns >= 0 && ns < ns_max){
            histogram[ns]++;
        }
        else if(ns >= ns_max){
            histogram[ns_max-1]++;
        }
    }

    for(int i = 0; i < ns_max; i++){
        printf("%d\n", histogram[i]);
    }
}

void measure_context_switch(int ns_max){
    int histogram[ns_max];
    memset(histogram, 0, sizeof(int)*ns_max);

    for(int i = 0; i < 1*1000*1000; i++){
        struct timespec tscA, tscB;
        struct tms tmsA, tmsB;
        uint64_t uintA, uintB;
        int ns;
 
        clock_gettime(CLOCK_MONOTONIC, &tscA);
        sched_yield();
        clock_gettime(CLOCK_MONOTONIC, &tscB);
        ns = (tscB.tv_nsec - tscA.tv_nsec)/10;
       
        if(ns >= 0 && ns < ns_max){
            histogram[ns]++;
        }
        else if(ns >= ns_max){
            histogram[ns_max-1]++;
        }
    }

    for(int i = 0; i < ns_max; i++){
        printf("%d\n", histogram[i]);
    }

}


int main(int argc, char *argv[])
{
    int mode = atoi(argv[1]);
    struct timespec buf;

    switch(mode){
        case(0):
            sleep(1);
            break;
        case(1):
            usleep(1000000);
            break;
        case(2):
            const struct timespec buf2 = timespec_normalized(1, 0);
            nanosleep(&buf2, &buf);
            break;
        case(3):
            busy_wait(timespec_normalized(1, 0));
            break;
        case(4):
            busy_wait_times(timespec_normalized(1, 0));
            break;
        case (5):
            busy_wait_rdtsc(timespec_normalized(1, 0));
            break;
        case (6):
            printf("%lu\n", measure_latency_of_timer(atoi(argv[2])));
            break;
        case(7):
            make_histogram_of_latency(atoi(argv[2]));
            break;
        case(8):
            measure_context_switch(atoi(argv[2]));
            break; 
    }

    return 0;
}