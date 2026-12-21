#include <iostream>
#include <limits>
#include "../include/vaultMenu.h"
#include "../include/Vault.h"
using namespace std;

void VaultMenuUI::displayVaultMenu()
{
    cout << "----------------------------------------";
    cout << "\n              VaultX" << endl;
    cout << "----------------------------------------";
    cout << "\n1. Add Credential\n2. View Credentials\n3. Search Credential\n4. Delete Credential\n5. Edit Credential\n6. Log Out\n";
}

int VaultMenuUI::getVaultChoice()
{
    int choice;
    cout << "Enter Your Choice: ";
    cin >> choice;

    if (cin.fail())
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return 0;
    }

    return choice;
}

void VaultMenuUI::runVaultMenu(VaultMenu &vault)
{

    bool run = true;
    while (run)
    {
        displayVaultMenu();
        int choice = getVaultChoice();
        switch (choice)
        {
        case 1:cout<<"Add Credential Selected."<<endl;
            vault.AddSecret();
            break;

        case 2:cout<<"View Credential Selected."<<endl;
            vault.ViewSecret();
            break;

        case 3:cout<<"Search Credential Selected."<<endl;
            vault.searchSecret();
            break;

        case 4:cout<<"Delete Credential Selected."<<endl;
            vault.DeleteSecret();
            break;

        case 5:cout<<"Edit Credential Selected."<<endl;
            vault.editSecret();
            break;
            
        case 6:cout<<"Logging Out..."<<endl;
            run = false;
            break;

        default:
            cout<<"Invalid Choice! Try Again."<<endl;
            break;
        }
    }
}
