#include "pool.h"
#include <mutex>
#include <iostream>

Task::Task() = default;
Task::~Task() = default;

ThreadPool::ThreadPool(int num_threads) {
    for (int i = 0; i < num_threads; i++) {
        threads.emplace_back(new std::thread(&ThreadPool::run_thread, this));
    }
}

ThreadPool::~ThreadPool() {
    for (std::thread *t: threads) {
        delete t;
    }
    threads.clear();

    for (Task *q: queue) {
        delete q;
    }
    queue.clear();
}

void ThreadPool::SubmitTask(const std::string &name, Task *task) {
    //TODO: Add task to queue, make sure to lock the queue
    
  

    mtx.lock();
    if(done){
	    mtx.unlock();
	    std::cout << "Cannot added task to queue" << std::endl;
	    return;
    } 

    task->name = name;
    queue.push_back(task);
    num_tasks_unserviced++;
    std::cout << "Added task" << std::endl;

    mtx.unlock();    
    
}

void ThreadPool::run_thread() {
    while (true) {
	
    	Task* task = nullptr;

        //TODO1: if done and no tasks left, break
        //TODO2: if no tasks left, continue
	

	mtx.lock();
	if(done && queue.empty()){
		mtx.unlock();
		break;
	}
	mtx.unlock();
	

	
        //TODO3: get task from queue, remove it from queue, and run it
        
	 mtx.lock();

        if(!queue.empty()){
                task = queue.front();
                queue.erase(queue.begin());
                task->running = true;
        }

        mtx.unlock();

        if(task){
           std::cout << "Started task" << std::endl;
           task->Run();
           task->running = false;
           std::cout << "Finished task" << std::endl;

           mtx.lock();
           num_tasks_unserviced--;
           mtx.unlock();

           //TODO4: delete task
           delete task;
           task = nullptr;
        } else {
           std::this_thread::yield();
        }
    }
}

// Remove Task t from queue if it's there
void ThreadPool::remove_task(Task *t) {
    mtx.lock();
    for (auto it = queue.begin(); it != queue.end();) {
        if (*it == t) {
	    delete *it;
            queue.erase(it);
            mtx.unlock();
            return;
        }
        ++it;
    }
    mtx.unlock();
}

void ThreadPool::Stop() {
    //TODO: Delete threads, but remember to wait for them to finish first
    std::cout << "Called Stop()" << std::endl;
    mtx.lock();

    done = true;

    mtx.unlock();

    for(auto& t : threads){
	    if(t->joinable()){
		    std::cout << "Stopping thread" << std::endl;
		    t->join();
	    } 
	    delete t;
   } 

   threads.clear();

   mtx.lock();

   for(auto& task : queue){
	   delete task;
   }
   queue.clear();
   num_tasks_unserviced = 0;

   mtx.unlock();
    
}
