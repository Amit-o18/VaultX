#include <fstream>
#include <iostream>
#include <filesystem>
#include <string>
#include "../include/json.hpp"
using namespace std;
using json = nlohmann::json;
#include "../include/Vault.h"
#include "../include/vaultMenu.h"
#include "../include/UserManager.h"
#include "../include/AuthManager.h"

namespace fs = std::filesystem;
bool UserManager::userExists(const string &username)
{
    return fs::exists("data/" + username);
}

void UserManager::createUser()
{
    string username;
    cout << "Enter UserName: ";
    getline(cin, username);
    if (username.empty())
    {
        cout << "Username cannot be empty.\n";
        return;
    }
    if (userExists(username))
    {
        cout << "User already exists!\n";
    }
    else
    {
        fs::create_directories("data/" + username);
        // ofstream masterFile("data/"+username+"/master.hash");
        ofstream vaultFile("data/" + username + "/vault.json");
        json vault;
        vault["secrets"] = json::array();
        vaultFile << setw(4) << vault;
        AuthManager A;
        A.createMasterPass(username);
        // masterFile.close();
        vaultFile.close();
        cout << "User created successfully!\n";
    }
}

void UserManager::loginUser()
{
    AuthManager A;
    string username;

    cout << "Enter username: ";
    getline(cin, username);
    if (username.empty())
    {
        cout << "Username cannot be empty.\n";
        return;
    }
    if (userExists(username))
    {
        cout << "User Found.." << endl;
        if (A.verifyPass(username))
        {
            cout << "Login Successful!\n";
            VaultMenu V(username);
            VaultMenuUI menu;
            menu.runVaultMenu(V);
        }
        else
        {
            cout << "Login Failed!\n";
        }
    }
    else
    {
        cout << "User Not Found.." << endl;
    }
}

void UserManager::deleteUser()
{
    AuthManager A;
    string username;
    cout << "Enter username to delete: ";
    getline(cin, username);

    if (username.empty())
    {
        cout << "Username cannot be empty.\n";
        return;
    }

    if (!userExists(username))
    {
        cout << "User Not Found.." << endl;
        return;
    }

    if (!A.verifyPass(username))
    {
        cout << "Authentication failed. User not deleted.\n";
        return;
    }

    string confirm;
    cout << "This will permanently delete all data of '" << username << "'.\n";
    cout << "Type DELETE to confirm: ";
    getline(cin, confirm);
    if (confirm != "DELETE")
    {
        cout << "Deletion cancelled.\n";
        return;
    }
    error_code ec;
    fs::remove_all("data/" + username, ec);

    if (ec)
    {
        cout << "Could not delete user: " << ec.message() << "\n";
    }
    else
    {
        cout << "User deleted successfully.\n";
    }
}

void UserManager::listUsers()
{
    if (!fs::exists("data"))
    {
        cout << "No users found.\n";
        return;
    }

    int count = 0;
    for (const auto &entry : fs::directory_iterator("data"))
    {
        if (entry.is_directory())
        {
            count++;
            cout << count << ". " << entry.path().filename().string() << endl;
        }
    }

    if (!count)
    {
        cout << "No users found.\n";
    }
}