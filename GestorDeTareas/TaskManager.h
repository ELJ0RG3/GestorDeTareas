#ifndef TASKMANAGER_H
#define TASKMANAGER_H

#include <vector>
#include <string>
#include "Task.h"

using namespace std;

class TaskManager {
private:
    vector<Task> tasks;
    string filename;
    int nextId;

public:
    TaskManager(const string& filename);

    void loadTasks();
    void saveTasks();
    void addTask(const string& name, const string& dueDate);
    void listTasks();
    bool deleteTask(int id);
};

#endif
