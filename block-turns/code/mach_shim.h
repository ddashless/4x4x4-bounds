#pragma once
// Linux stand-in for the few mach calls the programs use to read their memory footprint
#include <cstdio>
#include <unistd.h>
struct task_vm_info_data_t { unsigned long long phys_footprint; };
typedef unsigned mach_msg_type_number_t; typedef void* task_info_t;
#define TASK_VM_INFO 0
#define TASK_VM_INFO_COUNT 0
#define KERN_SUCCESS 0
inline int mach_task_self() { return 0; }
inline int task_info(int, int, task_info_t p, mach_msg_type_number_t*) {
  unsigned long a = 0, r = 0, s = 0; FILE* f = fopen("/proc/self/statm", "r"); if (!f) return 1;
  int k = fscanf(f, "%lu %lu %lu", &a, &r, &s); fclose(f); if (k != 3) return 1;
  ((task_vm_info_data_t*)p)->phys_footprint = (unsigned long long)(r - s) * sysconf(_SC_PAGESIZE); return 0; }
