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
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <string>

using namespace std;

//Prototypes
vector<string> getTokenVector(string);
int findSpecialCharacterPos(vector<string>);
void useOperation(vector<string>, int);

int main(){
    char cwd[1024];
    int specialPos = -1;
   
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

        } else if((specialPos = findSpecialCharacterPos(cmdTokens)) != -1){ // '>', '<', '|'
            useOperation(cmdTokens, specialPos);
        } else { //execvp
            
        }

        //Reset the STDIn and STDOut

    }
} //end of main method

vector<string> getTokenVector(string userLine){
    vector<string> tmpVec;
    vector<string> tmpVec;

    stringstream streamObj = stringstream(userLine);
    string currentToken;
    while(streamObj >> currentToken){
        tmpVec.push_back(currentToken);
    }   
    return tmpVec;
}

int findSpecialCharacterPos(vector<string> tokenCMD){
    for(int i = 0; i < tokenCMD.size(); i++){
        if(tokenCMD[i] == "|" || tokenCMD[i] == "<" || tokenCMD[i] == ">"){
            return i;
        }
    }//end of for loop
    return -1;
}//end of findSpecialCharacterPos

void useOperation(vector<string> tokenCMD, int specialPos){
    vector<string> args1(tokenCMD.begin(), tokenCMD.begin() + specialPos);
    vector<string> args2(tokenCMD.begin() + specialPos + 1, tokenCMD.end());
    if(tokenCMD[specialPos] == ">"){ //REDIRECT OUTPUT -----------------------------------------
        //Grabbing output file. Clearing the file if it exists
        string outputFile = args2[0];

        if(access(outputFile.c_str(), F_OK) != -1){ //Returns true if it exists
            ofstream temp(outputFile, ios::trunc);
            temp.close();
        }

        //Fork and run execvp to run command
        pid_t pid;
        if((pid = fork()) == -1){
	        perror("Failed to create Child Instance; Exiting Program.");
	        exit(1);
        }

        if(pid > 0){ //Parent
            wait(0);
        } else { //Child
        //Creating C-String for execvp
        char * args1_cstr[args1.size() + 1];
        for(int i = 0; i < args1.size(); i++){
	        args1_cstr[i] = (char*) args1[i].c_str();
        }
        args1_cstr[args1.size()] = NULL;

        //Change output to file
        int outFd = open(((char*)outputFile.c_str()), O_WRONLY | O_CREAT, 0666);
        int orgOut = dup(1);
        dup2(outFd, 1);

        //Run command that will redirect to output file
        if(execvp(args1_cstr[0], args1_cstr) < 0){
	        perror("Failed to change the execution image. Exiting Program.");
	        exit(1);
        }
            dup2(orgOut, 1);
        }
    } else if (tokenCMD[specialPos] == "<"){ //REDIRECT INPUT ----------------------------------
        //Grabbing input file
        string inputFile = args2[0];
        //Fork and run execvp to run command
        pid_t pid;
        if((pid = fork()) == -1){
	        perror("Failed to create Child Instance; Exiting Program.");
	        exit(1);
        }

        if(pid > 0){ //Parent
            wait(0);
        } else { //Child
        //Creating C-String for execvp
        char * args1_cstr[args1.size() + 1];
        for(int i = 0; i < args1.size(); i++){
	        args1_cstr[i] = (char*) args1[i].c_str();
        }
        args1_cstr[args1.size()] = NULL;

        //Change input to file
        int inFd = open(((char*)inputFile.c_str()), O_RDONLY);
        int orgIn = dup(0);
        dup2(inFd, 0);

        //Run command that will redirect to output file
        if(execvp(args1_cstr[0], args1_cstr) < 0){
	        perror("Failed to change the execution image. Exiting Program.");
	        exit(1);
        }
            dup2(orgIn, 0);
        }
    } else { //PIPING --------------------------------------------------------------------------
        //Convert to C-Strings
        char * args1_cstr[args1.size() + 1];
        char * args2_cstr[args2.size() + 1];

        for(int i = 0; i < args1.size(); i++){
            args1_cstr[i] = (char*) args1[i].c_str();
        }
        args1_cstr[args1.size()] = NULL;
        for(int i = 0; i < args2.size(); i++){
            args2_cstr[i] = (char*) args2[i].c_str();
        }
        args2_cstr[args2.size()] = NULL;

        //Set up for Piping and Forking
        int fd_pipe[2];
        pid_t curr_pid;

        if(pipe(fd_pipe) < 0){
            perror("Could not Pipe; Exiting Program.");
            exit(1);
        }

        //Creating a Child instance
        if((curr_pid = fork()) == -1) {
	        perror("Failed to create Child Instance; Exiting Program.");
	        exit(1);
        }

        //Running First Command
        //In - 0, Out - 1, Err - 2
        //pipe_index = 0 -> read, pipe_index = 1 -> write
        if(curr_pid == 0){ //Child Process
            dup2(fd_pipe[1], 1); //Redirect STDOUt to pipe
            close(fd_pipe[0]); //Closing original descriptors
            close(fd_pipe[1]);

            execvp(args1_cstr[0], args1_cstr);
            perror("Failed to change the execution image. Exiting Program.");
	        exit(1);
        }

        //Creating a Second Child instance for second input
        if((curr_pid = fork()) == -1) {
	        perror("Failed to create Child Instance; Exiting Program.");
	        exit(1);
        }

        if(curr_pid == 0){
            dup2(fd_pipe[0], 0);
            close(fd_pipe[0]); //Closing original descriptors
            close(fd_pipe[1]);
            
            execvp(args2_cstr[0], args2_cstr);
            perror("Failed to change the execution image. Exiting Program.");
	        exit(1);            
        }

        close(fd_pipe[0]);
        close(fd_pipe[1]);
        wait(NULL);
        wait(NULL);
    }
}//end of useOperation
