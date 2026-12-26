/************************************************************************** *//*
    date = 11.12.2026

    file @shell.cpp

    author = Gorkem Sarac (sudo/gorkemstryy from github)
******************************************************************************/
#include <cctype>
#include <cstdlib>
#include <iostream>
#include <string>
#include <stdio.h>
#include <filesystem>

using namespace std;
namespace fs = std::filesystem;

void command_ifconfig(){


}

void command_ping(const string& ip) {
  for (char c : ip){
    if (!isalnum(static_cast<unsigned char>(c)) && c != '.' && c!=':' && c!='-') {
      cout << "Invalid ip adress.\n";
      return;
    }
  }
  string cmd = "ping -c 1 " + ip + " > /dev/null 2>&1";
  int result = system(cmd.c_str());
  if(result==0){
    cout << "Packets sent: 1 Success\n";
  }
  else{
    cout << "Packets sent : 1 Failed\n";
    return;
  }
}

void command_ls() {
    fs::path current_state = fs::current_path();
    cout << "Directory of " << current_state.string() << "\n\n";

    for (const auto& it : fs::directory_iterator(current_state)) {
        cout << it.path().filename().string() << "\n";
    }
}

int main() {
    string input;

    while (true) {
        cout << fs::current_path().filename().string() << " > ";
        if (!(cin >> input)) break;

        if (input == "ls") {
            command_ls();
        }
        else if (input == "cd") {
            string aimed_directory;
            cin >> aimed_directory;

            if (fs::exists(aimed_directory) && fs::is_directory(aimed_directory)) {
                fs::current_path(aimed_directory); // the shell spawn directory
            } else {
                cout << "No directory Found..\n";
            }
        }
        else if (input=="ping"){
            string ip;
            cin >> ip;
            command_ping(ip);
        }
        else if (input == "exit") {
            break;
        }
    }

    return 0;
}