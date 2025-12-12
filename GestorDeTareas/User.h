#ifndef USER_H
#define USER_H

#include <string>
using namespace std;

class User {
private:
    string email;
    string password;

public:
    User() {}
    User(string e, string p)
        : email(e), password(p) {
    }

    string getEmail() const { return email; }
    string getPassword() const { return password; }
};

#endif
