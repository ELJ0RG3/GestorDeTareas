#ifndef LOGINSYSTEM_H
#define LOGINSYSTEM_H

#include <vector>
#include "User.h"
using namespace std;

class LoginSystem {
private:
    vector<User> users;
    string filename;

public:
    LoginSystem(string file);
    void loadUsers();
    bool authenticate(string email, string password);
    bool registerUser(string email, string password);
    bool userExists(string email);
};

#endif

