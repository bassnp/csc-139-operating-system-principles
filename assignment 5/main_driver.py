"""
In main, each scheduler will be assigned a predefined set of tasks and will schedule the tasks based on the selected scheduling algorithm. 
Each task is assigned a priority and CPU burst in the TASKS variable.
"""
from scheduling_algorithms import *

# Task is a py class model that defines the structure for tasks
# It holds all the necessary info about each task for the algorithims to use
class Task:
    def __init__(self, name: str, priority: int, cpu_burst: int, time_arrived: int = 0) -> None:
        # Required Init
        self.name = name
        self.priority = priority
        self.cpu_burst = cpu_burst
        
        # Runtime Modifiers
        self.burst_time_remaining = cpu_burst
        self.time_arrived = time_arrived
        self.time_started = None
        self.time_compltd = None

# This is a basic handler for managing the task states between each algorithm run
class AlgorithmTasks:
    def __init__(self, tasks: list[Task]) -> None:
        self.tasks = tasks
        
    def reset(self):
        for task in self.tasks:
            task.burst_time_remaining = task.cpu_burst
            task.time_started = None
            task.time_compltd = None
            
    def get_fresh(self):
        self.reset()
        return self.tasks
    
    def get(self):
        return self.tasks

# DEFINE THE DEFAULT TASKS HERE:
TASKS = AlgorithmTasks([
    Task("T1", 4, 20),
    Task("T2", 2, 25),
    Task("T3", 3, 25),
    Task("T4", 3, 15),
    Task("T5", 10, 10)
])

# The round robin ms slice duration
RR_TIME = 10

def get_task_avg_times(tasks):
    time_turnaround = 0
    time_response = 0
    time_waiting = 0
    
    for task in tasks: 
        curr_turnaround  = task.time_compltd - task.time_arrived
        time_turnaround += curr_turnaround
        time_waiting    += curr_turnaround - task.cpu_burst
        time_response   += task.time_started - task.time_arrived
    
    num_tasks = len(tasks)
    
    print(f"  Turnaround Time : {time_turnaround / num_tasks}")
    print(f"  Waiting Time    : {time_waiting / num_tasks}")
    print(f"  Response Time   : {time_response / num_tasks}")

def main():
    print("\nFirst Come First Serve")
    
    fcfs_schdlr = FCFS_Scheduler(TASKS.get_fresh())
    fcfs_schdlr.run_scheduled_tasks()
    get_task_avg_times(TASKS.get())

    print("\nShortest Job First")
    sjf_schdlr = SJF_Scheduler(TASKS.get_fresh())
    sjf_schdlr.run_scheduled_tasks()
    get_task_avg_times(TASKS.get())

    print("\nPriority")
    priority = Priority_Scheduler(TASKS.get_fresh())
    priority.run_scheduled_tasks()
    get_task_avg_times(TASKS.get())

    print("\nRound Robin")
    round_robin_schdlr = RoundRobin_Scheduler(TASKS.get_fresh(), RR_TIME)
    round_robin_schdlr.run_scheduled_tasks()
    get_task_avg_times(TASKS.get())

    print("\nPriority + Round Robin")
    priority_rr_schdlr = PriorityRoundRobin_Scheduler(TASKS.get_fresh(), RR_TIME)
    priority_rr_schdlr.run_scheduled_tasks()
    get_task_avg_times(TASKS.get())

if __name__ == "__main__":
    main()
