#include<iostream>
#include<fstream>
#include "../include/json.hpp"
#include"../include/Vault.h"
using ordered_json = nlohmann::ordered_json;
using namespace std;

void VaultMenu::showMenu(){
    int choice=0;
    while(choice!=4){
        cout<<"1. Add Credential. "<<endl;
        cout<<"2. View Credential. "<<endl;
        cout<<"3. Delete Credential. "<<endl;
        cout<<"4. Log Out. "<<endl;
        
        cout<<"Enter Your Choice: ";
        cin>>choice;
        switch(choice){
            case 1:AddSecret();
            break;
            case 2:ViewSecret();
            break;
            case 3:DeleteSecret();
            break;
            case 4:LogOut();
            break;
            default:
            cout<<"Invalid choice\nTry Again.";
        }
    }
}

void VaultMenu::AddSecret(){
    string title,category,content;
    cin.ignore();
    cout<<"Add Title: ";
    getline(cin,title);
    cout<<"Category: ";
    getline(cin,category);
    cout<<"Add Content (Type END on a new line to finish): ";
    string temp;
    while(true){
        getline(cin,temp);
        if(temp=="END" || temp=="end")
            break;
        content.append(temp);
        content.append("\n");
    }
    ifstream input("data/" + username + "/vault.json");

    if (!input.is_open()) {
        cout << "Error: Unable to open vault file.\n";
        return;
    }

    ordered_json vault;
    input >> vault;
    input.close();

    
    ordered_json  secret;
    secret["title"] = title;
    secret["category"] = category;
    secret["content"] = content;

    
    vault["secrets"].push_back(secret);

   
    ofstream output("data/" + username + "/vault.json");

    if (!output.is_open()) {
        cout << "Error: Unable to save vault file.\n";
        return;
    }

    output << setw(4) << vault;
    output.close();

    cout << "Secret added successfully.\n";
}

void VaultMenu::ViewSecret(){
    ifstream file("data/"+username+"/vault.json");
    if(!file.is_open()){
        cout<<"Error: Unable to open vault file.";
        return;
    }
    ordered_json vault;
    file>>vault;
    file.close();
    if(vault["secrets"].empty()){
        cout << "Vault is empty.\n";
        return;
   }
    for (auto &secret : vault["secrets"]){
       cout << "Title    : " << secret["title"] << '\n';
       cout << "Category : " << secret["category"] << '\n';
       cout << "Content:\n";
       cout << secret["content"].get<string>();
       cout << "--------------------------\n";
    }
}

void VaultMenu::DeleteSecret(){
    ifstream file("data/"+username+"/vault.json");
    if(!file.is_open()){
        cout<<"Error: Unable to open vault file.";
        return;
    }

    ordered_json vault;
    file>>vault;
    file.close();

    if(vault["secrets"].empty()){
        cout << "Vault is empty. No secrets to delete.\n";
        return;
    }

    string titleToDelete;
    cin.ignore();
    cout << "Enter the title of the secret to delete: ";
    getline(cin, titleToDelete);
    bool found = false;
    for(int i=0; i<vault["secrets"].size();i++){
       if(vault["secrets"][i]["title"] == titleToDelete){
            vault["secrets"].erase(vault["secrets"].begin() +i);
            cout<<"Secret deleted successfully.\n";
            found = true;
           
            break;
       }
    }
    if(found){
         ofstream output("data/" + username + "/vault.json");
            if (!output.is_open()) {
                cout << "Error: Unable to save vault file.\n";
                return;
            }
            output << setw(4) << vault;
            output.close();
    }else{
        cout<<"Secret with the title '"<<titleToDelete<<"' not found.\n";
    }
}

void VaultMenu::LogOut(){
    cout << "Logged Out\n";
}

VaultMenu::VaultMenu(string user){
    username=user;
}

void VaultMenu::testJSON() {
    ifstream file("data/" + username + "/vault.json");

    if (!file.is_open()) {
        cout << "Unable to open file.\n";
        return;
    }

    ordered_json vault;
    file >> vault;
}