#include "TaskManager.h"
#include <fstream>
#include <iostream>

using namespace std;

TaskManager::TaskManager(const string& filename)
    : filename(filename), nextId(1) {
    loadTasks();
}

void TaskManager::loadTasks() {
    ifstream file(filename);
    if (!file.is_open())
        return;

    string line;
    while (getline(file, line)) {
        if (line.size() > 0) {
            Task t = Task::deserialize(line);
            tasks.push_back(t);
            if (t.getId() >= nextId)
                nextId = t.getId() + 1;
        }
    }
    file.close();
}

void TaskManager::saveTasks() {
    ofstream file(filename);
    for (const auto& t : tasks) {
        file << t.serialize() << endl;
    }
    file.close();
}

void TaskManager::addTask(const string& name, const string& dueDate) {
    Task t(nextId++, name, dueDate);
    tasks.push_back(t);
    saveTasks();
}

void TaskManager::listTasks() {
    if (tasks.empty()) {
        cout << "No hay tareas.\n";
        return;
    }
    for (const auto& t : tasks) {
        cout << "[" << t.getId() << "] " << t.getName()
            << " (Vence: " << t.getDueDate() << ")\n";
    }
}

bool TaskManager::deleteTask(int id) {
    for (size_t i = 0; i < tasks.size(); i++) {
        if (tasks[i].getId() == id) {
            tasks.erase(tasks.begin() + i);
            saveTasks();
            return true;
        }
    }
    return false;
}
