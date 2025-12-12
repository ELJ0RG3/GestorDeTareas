#include <iostream>
#include <string>
#include "LoginSystem.h"
#include "TaskManager.h"
using namespace std;

int main() {
    LoginSystem login("users.txt");

    while (true) {
        cout << "\n=== MENU PRINCIPAL ===\n";
        cout << "1. Crear cuenta\n";
        cout << "2. Iniciar sesión\n";
        cout << "0. Salir\n";
        cout << "Opción: ";
        int op;
        cin >> op;
        cin.ignore();

        if (op == 1) {
            string email, pass;
            cout << "Correo: ";
            getline(cin, email);
            cout << "Contraseña: ";
            getline(cin, pass);

            if (login.registerUser(email, pass))
                cout << "Cuenta creada correctamente.\n";
            else
                cout << "El usuario ya existe.\n";

        }
        else if (op == 2) {
            string email, pass;
            cout << "Correo: ";
            getline(cin, email);
            cout << "Contraseña: ";
            getline(cin, pass);

            if (login.authenticate(email, pass)) {
                cout << "Inicio de sesión exitoso.\n";

                string filename = "tasks_" + email + ".txt";
                TaskManager tm(filename);

                while (true) {
                    cout << "\n=== MENU DE TAREAS ===\n";
                    cout << "1. Crear tarea\n";
                    cout << "2. Ver tareas\n";
                    cout << "3. Borrar tarea\n";
                    cout << "4. Cerrar sesión\n";
                    cout << "Opción: ";
                    int op2;
                    cin >> op2;
                    cin.ignore();

                    if (op2 == 1) {
                        string name, date;
                        cout << "Nombre de la tarea (ej: sacar basura): ";
                        getline(cin, name);
                        cout << "Fecha de vencimiento (yyyy-mm-dd): ";
                        getline(cin, date);
                        tm.addTask(name, date);

                    }
                    else if (op2 == 2) {
                        tm.listTasks();

                    }
                    else if (op2 == 3) {
                        int id;
                        tm.listTasks();
                        cout << "ID de la tarea a borrar: ";
                        cin >> id;
                        cin.ignore();
                        if (tm.deleteTask(id))
                            cout << "Tarea eliminada.\n";
                        else
                            cout << "No existe una tarea con ese ID.\n";

                    }
                    else if (op2 == 4) {
                        break;
                    }
                }

            }
            else {
                cout << "Correo o contraseña incorrectos.\n";
            }

        }
        else if (op == 0) {
            break;
        }
    }

    return 0;
}
