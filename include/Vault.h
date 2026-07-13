#pragma once
#include <string>

class VaultMenu{
    private:
        std::string username;
    public:
        VaultMenu(std::string user);
        void AddSecret();
        void ViewSecret();
        void DeleteSecret();
        void LogOut();
        void editSecret();
        void searchSecret();
};