#include "LoginSystem.h"
#include <fstream>
#include <sstream>

LoginSystem::LoginSystem(string file) {
    filename = file;
    loadUsers();
}

void LoginSystem::loadUsers() {
    users.clear();
    ifstream in(filename);
    string line;

    while (getline(in, line)) {
        if (line.empty()) continue;

        string email, pass;
        stringstream ss(line);

        getline(ss, email, '|');
        getline(ss, pass, '|');

        users.push_back(User(email, pass));
    }
}

bool LoginSystem::authenticate(string email, string password) {
    for (auto& u : users) {
        if (u.getEmail() == email && u.getPassword() == password) {
            return true;
        }
    }
    return false;
}

bool LoginSystem::userExists(string email) {
    for (auto& u : users) {
        if (u.getEmail() == email) return true;
    }
    return false;
}

bool LoginSystem::registerUser(string email, string password) {
    if (userExists(email)) return false;

    ofstream out(filename, ios::app);
    out << email << "|" << password << "\n";

    users.push_back(User(email, password));
    return true;
}
