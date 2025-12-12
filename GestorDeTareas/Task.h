#ifndef TASK_H
#define TASK_H

#include <string>
using namespace std;

class Task {
private:
    int id;
    string name;
    string dueDate;

public:
    Task() {}
    Task(int i, string n, string d)
        : id(i), name(n), dueDate(d) {
    }

    int getId() const { return id; }
    string getName() const { return name; }
    string getDueDate() const { return dueDate; }

    string serialize() const {
        return to_string(id) + "|" + name + "|" + dueDate;
    }

    static Task deserialize(const string& line) {
        size_t p1 = line.find('|');
        size_t p2 = line.find('|', p1 + 1);

        int id = stoi(line.substr(0, p1));
        string name = line.substr(p1 + 1, p2 - p1 - 1);
        string due = line.substr(p2 + 1);

        return Task(id, name, due);
    }
};

#endif
