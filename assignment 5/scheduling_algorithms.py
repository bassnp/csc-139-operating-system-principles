# This is the module that contains all of the scheduling algorithms
"""
- First-come, first-served (FCFS), which schedules tasks in the order in which they request the CPU.
- Shortest-job-first (SJF), which schedules tasks in order of the length of the tasks' next CPU burst.
- Priority scheduling, which schedules tasks based on priority.
- Round-robin (RR) scheduling, where each task is run for a time quantum (or for the remainder of its CPU burstg).
- Priority with round-robin, which schedules tasks in order of priority and uses round-robin scheduling for tasks with equal priority.

Priorities range from 1 to 10, where a higher numeric value indicates a higher relative priority. For round-robin scheduling, the length of a time quantum is 10 milliseconds.
"""

# This is the cpu simulater function that "runs the task"
# What is really happening is the values in the task are deducted from the given time duration
def run_cpu_task(task, rr_time):
    actual_time = rr_time
    
    if task.burst_time_remaining < rr_time:
        actual_time = task.burst_time_remaining
        
    task.burst_time_remaining -= actual_time
    return actual_time

class FCFS_Scheduler:
    # First Come First Serve
    # Simply this scheduler runs the tasks in order that they arrive
    def __init__(self, tasks):
        self.tasks = list(tasks)
        self.time_curr = 0

    def run_scheduled_tasks(self):
        for task in self.tasks:
            task.time_started = self.time_curr
            self.time_curr += run_cpu_task(task, task.burst_time_remaining)
            task.time_compltd = self.time_curr


class SJF_Scheduler:
    # Shortest Job First
    # This runs the shortest tasks first
    def __init__(self, tasks):
        self.tasks = list(tasks)
        self.time_curr = 0

    def run_scheduled_tasks(self):
        while self.tasks:
            # Find the shortest task
            task_shortest = self.tasks[0]
            for task in self.tasks:
                if task.burst_time_remaining < task_shortest.burst_time_remaining:
                    task_shortest = task
            
            # Run and remove currently shortest task 
            self.tasks.remove(task_shortest)
            task_shortest.time_started = self.time_curr
            self.time_curr += run_cpu_task(task_shortest, task_shortest.burst_time_remaining)
            task_shortest.time_compltd = self.time_curr


class Priority_Scheduler:
    # Priority scheduling
    # Highest priority first
    def __init__(self, tasks):
        self.tasks = list(tasks)
        self.time_curr = 0

    def run_scheduled_tasks(self):
        while self.tasks:
            # Find highest priority (larger == higher priority)
            task_highest = self.tasks[0]
            for task in self.tasks:
                if task.priority > task_highest.priority:
                    task_highest = task

            # Run and remove currently highest priority task
            self.tasks.remove(task_highest)
            task_highest.time_started = self.time_curr
            self.time_curr += run_cpu_task(task_highest, task_highest.burst_time_remaining)
            task_highest.time_compltd = self.time_curr


class RoundRobin_Scheduler:
    # Round Robin
    # Give each task an alloted time, then rotate to the next task
    def __init__(self, tasks, quantum=10):
        self.quantum = quantum 
        self.queue = list(tasks) # copy as to not mutate
        self.time_curr = 0

    def run_scheduled_tasks(self):
        while self.queue:
            task = self.queue.pop(0)
            if task.time_started is None:
                task.time_started = self.time_curr

            # Redundant but clean
            self.time_curr += run_cpu_task(task, self.quantum)
            
            # If not done put it back in the queue
            if task.burst_time_remaining > 0:
                self.queue.append(task)
            else:
                task.time_compltd = self.time_curr


class PriorityRoundRobin_Scheduler:
    # Priority + Round Robin
    # There are multiple queues layered by priority that have round robin occuring within each
    def __init__(self, tasks, quantum=10):
        self.quantum = quantum
        self.time_curr = 0
        
        # anti mutations
        self.queues = {}
        for task in list(tasks):
            if task.priority not in self.queues:
                self.queues[task.priority] = []
            self.queues[task.priority].append(task)

    def run_scheduled_tasks(self):
        while any(queue for queue in self.queues.values()):
            # Get highest priority queue
            highest_priority = max(p for p, q in self.queues.items() if q)
            queue = self.queues[highest_priority]
            task = queue.pop(0)
            
            if task.time_started is None:
                task.time_started = self.time_curr
            
            # Redundant but clean
            self.time_curr += run_cpu_task(task, self.quantum)
            
            # If not done put it back in the queue
            if task.burst_time_remaining > 0:
                queue.append(task)
            else:
                task.time_compltd = self.time_curr
