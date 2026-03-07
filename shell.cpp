/*
CS442_002 Project 4 Assingment
Contributers: Alex Witt, Ben Greene, Ryan Herron
https://github.com/Ben-Greene/CS442A4
Project use for University of Wisconsin - STOUT
*/

#include <iostream>
#include <vector>
#include <fstream>
#include <unistd.h>
#include <string>
#include <stdlib.h>
#include <sstream>
#include <sys/wait.h>

using namespace std;

//Prototypes
vector<string> getTokenVector(string);

int main(){

     char cwd[1024];
   
    while(true){ //Infinite Loop for terminal
        string userInput;
        cout << "calzone@eStout-ComputerName:$ ";
        getline(cin, userInput);
        vector<string> cmdTokens = getTokenVector(userInput);

        if(cmdTokens.size() == 0){
            continue; // If blank input, just keeps going 
        }

        if(cmdTokens[0] == "exit"){
            exit(0);
        } 

        //Check for STDIn and STDOut Redirection


        else if(cmdTokens[0] == "pwd"){
            string currdir = getcwd(cwd, sizeof(cwd));
            cout<<currdir<<endl; 
        
        }
        else { //execvp
            cout << "Command '" << cmdTokens[0] << "' not built in, running execvp implementation" << endl;
            vector<char*> args;

            for(int i = 0; i < cmdTokens.size(); i++){
                args.push_back(const_cast<char*>(cmdTokens[i].c_str()));
            }
            args.push_back(NULL);

            pid_t pid = fork();

            if(pid < 0){
                perror("Fork Failed :(");
            }
            else if(pid == 0){
                execvp(args[0], args.data());
                perror("Hmm... either execvp failed or command does not exist");
                exit(1);
            }
            else {
                wait(NULL);
            }
        }


        //Reset the STDIn and STDOut

    }
} //end of main method

vector<string> getTokenVector(string userLine){
    vector<string> tmpVec;

    stringstream streamObj(userLine);
    string currentToken;

    while(streamObj >> currentToken){
        tmpVec.push_back(currentToken);
    }

    return tmpVec;
}
