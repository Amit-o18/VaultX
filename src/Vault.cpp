#include<iostream>
#include<fstream>
#include "../include/Vault.h"
#include "../include/json.hpp"
#include "../include/Utils.h"
using ordered_json = nlohmann::ordered_json;
using namespace std;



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




void VaultMenu::editSecret(){
    ifstream file("data/"+username+"/vault.json");
     if(!file.is_open()){
        cout<<"Error: Unable to open vault file.";
        return;
    }

    ordered_json vault;
    file>>vault;
    file.close();

    if(vault["secrets"].empty()){
        cout << "Vault is empty. No secrets to edit.\n";
        return;
    }

    string titleToEdit;
    cin.ignore();
    cout << "Enter the title of the secret to edit: ";
    getline(cin, titleToEdit);

    bool found = false;

    for(int i=0;i<vault["secrets"].size();i++){
        if(vault["secrets"][i]["title"] == titleToEdit){
            found = true;
            cout << "\nCurrent Secret\n";
            cout << "Title    : " << vault["secrets"][i]["title"] << '\n';
            cout << "Category : " << vault["secrets"][i]["category"] << '\n';
            cout << "Content:\n";
            cout << vault["secrets"][i]["content"].get<string>();


            string newTitle, newCategory, newContent;
            cout << "Enter new title (leave empty to keep current): ";
            getline(cin, newTitle);
            cout << "Enter new category (leave empty to keep current): ";
            getline(cin, newCategory);
            cout << "Enter new content (Type END to finish): ";
            string temp;
            while(true){
                getline(cin,temp);
                if(temp=="END" || temp=="end")
                    break;
                newContent.append(temp);
                newContent.append("\n");
            }

            if(!newTitle.empty()){
                vault["secrets"][i]["title"]=newTitle;
            } 

            if(!newCategory.empty()){
                vault["secrets"][i]["category"]=newCategory;
            }

            if(!newContent.empty()){
                vault["secrets"][i]["content"]=newContent;
            }
            break;
        }
    }
            if(found){
                ofstream file("data/"+username+"/vault.json");
                if(!file.is_open()){
                    cout<<"Error: Unable to save vault file.";
                    return;
                }
                file<<setw(4)<<vault;
                file.close();
                cout<<"Secret updated successfully.\n";
            }else{
                cout<<"Secret with the title '"<<titleToEdit<<"' not found.\n";
            }
}





void VaultMenu::searchSecret(){
    ifstream file("data/"+username+"/vault.json");
    if(!file.is_open()){
        cout<<"Error: Unable to open vault file.\n";
        return;
    }
    ordered_json vault;
    file>>vault;
    file.close();
    if(vault["secrets"].empty()){
        cout << "Vault is empty.\n";
        return;
    }
    string titleToSearch;
    cin.ignore();
    cout<<"Enter the title to search: ";
    getline(cin,titleToSearch);
    if(titleToSearch.empty()){
        cout<<"Search title cannot be empty.\n";
        return;
    }
    string key = toLower(titleToSearch);
    bool found=false;
    for(auto &secret : vault["secrets"]){
        string title = toLower(secret["title"].get<string>());
        if(title.find(key) != string::npos){
            cout<<"Title: "<<secret["title"].get<string>()<<endl;
            cout<<"Category: "<<secret["category"].get<string>()<<endl;
            cout<<"Content:\n"<<secret["content"].get<string>()<<endl;
            found = true;
        }
    }
    if(!found){
        cout<<"Secret with the title '"<<titleToSearch<<"' not found.\n";
    }
}