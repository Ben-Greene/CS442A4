/*
CS442_002 Project 4 Assingment
Contributers: Alex Witt, Ben Greene, Ryan Herron
https://github.com/Ben-Greene/CS442A4
Project use for University of Wisconsin - STOUT
*/

/*
PLEASE SEE README.txt
EXTRA CREDIT:
- We utilized a GitHub repository to program together.
link to repository: https://github.com/Ben-Greene/CS442A4

- We implemented the function "cd".
  - Our console can go into and go out of directories.
  - You can hop into one directory at a time or multiple. Same with hoping out.
    e.g "cd testDir/testDir2" and "cd ../..".
  - We did NOT add the functionality to hop out and advance to a different directory at the same time like "cd ../testDir".
  - We did NOT implement "cd  " that would redirect you to the root.

- Honorable Mentions: We added color to the terminal to better readability.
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
#include <string.h>
#include <limits.h>

#define MAGENTA "\033[35m"
#define GREEN   "\033[32m"
#define RED     "\033[31m"
#define YELLOW  "\033[33m"
#define RESET   "\033[0m"

using namespace std;

vector<string> histVec; //store entered values from user into vector

//Prototypes
vector<string> getTokenVector(string);
int findSpecialCharacterPos(vector<string>);
void useOperation(vector<string>, int);
vector<string> tokenizeByBackslash(string);
void Read_Hist_File();
void Write_Hist_File();
void Create_Hist_File();
string getUsername(vector<string>);
void manageDirectory(vector<string>, vector<string>&);


int main(){
    char cwd[1024];
    char *root;
    root = getcwd(cwd, sizeof(cwd));
    vector<string> currDirectory;
    int specialPos = -1;
    Read_Hist_File(); //reads data from history file to history vector

    while(true){ //Infinite Loop for terminal
        string userInput;

        cout<<getUsername(currDirectory);
        //cout << "calzone@eStout-ComputerName:$ ";
        getline(cin, userInput);
        vector<string> cmdTokens = getTokenVector(userInput);
        histVec.push_back(userInput);
        
        if(cmdTokens.size() == 0){
            continue; // If blank input, just keeps going 
        }

        else if(cmdTokens[0] == "exit"){
            if(chdir(root) == -1){
                cout << RED << "ERROR: COULD NOT EXIT PROPERLY" << RESET << endl;
            }
            Write_Hist_File();
            exit(0);
        } 

        else if(cmdTokens[0] == "cd"){
            manageDirectory(cmdTokens, currDirectory);
        }
        

        //Check for STDIn and STDOut Redirection
        else if((specialPos = findSpecialCharacterPos(cmdTokens)) != -1){ // '>', '<', '|'
                    useOperation(cmdTokens, specialPos);
                }

        else if(cmdTokens[0] == "pwd"){
            string currdir = getcwd(cwd, sizeof(cwd));
            cout<<MAGENTA<<currdir<<RESET<<endl; 
        
        } 
        
        else if(cmdTokens[0] == "history"){ //print user history
           for(int i = 0; i < histVec.size(); i++){ 
            cout<<i+1<<" "<<histVec[i]<<endl;
           }
        } 
        else { //execvp
            cout << YELLOW << "Command '" << cmdTokens[0] << "' not built in, running execvp implementation\n" << RESET << endl;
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
    }
} //end of main method

void manageDirectory(vector<string> cmdTokens, vector<string>& currDirectory){
    char buf[1024];
    char  *gdir;
    char  *dir;
    char  *to;
    //Attempt to change directory
    gdir = getcwd(buf, sizeof(buf));
    dir = strcat(gdir, "/");
    to = strcat(dir, cmdTokens[1].c_str());

    if(chdir(to) != -1){ //if succesfully changes directory
        if(cmdTokens[1].find("..") != string::npos){
            for(string dot : tokenizeByBackslash(cmdTokens[1])){
                    currDirectory.pop_back();
            }
        } else {
            vector<string> temp = tokenizeByBackslash(cmdTokens[1]);
            for(string token : temp){
                currDirectory.push_back(token);
            }
        }
    }
    else{
        cout<<RED<<"Folder Does Not Exist YOUFAILTRYAGAIN"<<RESET<<endl;
    }
}

vector<string> tokenizeByBackslash(string input){
    stringstream streamObj(input);
    string temp;
    vector<string> tokens;
    while(getline(streamObj, temp, '/')){
        tokens.push_back(temp);
    }
    return tokens;
}

string getUsername(vector<string> currDirectory){
    //Gets PC name
    char cwd[1024];
    char hostname[100];
    gethostname(hostname, sizeof(hostname));
    string host = hostname;

    //Get login -r
    string root = getcwd(cwd, sizeof(cwd));
    vector<string> tokens = tokenizeByBackslash(root);

    //Construct current directory string
    string current_directory = "";
    for(string dir : currDirectory){
        current_directory = current_directory + "/" + dir;
    }

    string username = GREEN + tokens[2] + "@" + host + RESET + ":" + MAGENTA + "~"  + current_directory + RESET + "$ ";
    return username;
}

//loads the current history into vector from text file
//if no history file than create one
void Read_Hist_File(){
    string fileInput;
    fstream historyFile("history.txt"); //open the file containing the user history
    if(!historyFile){
        Create_Hist_File();
        Read_Hist_File();
    }
    while(getline(historyFile, fileInput)){
        histVec.push_back(fileInput);
    }
    
    historyFile.close();

}
//write new commands to the history file
void Write_Hist_File(){
    fstream historyFile("history.txt");
    if(!historyFile){
        cout<<RED<<"History file not open"<<RESET<<endl;
    }

    for(int i=0; i < histVec.size(); i++){
        historyFile << histVec[i] << endl;
    }

    historyFile.close();
}
//creates history file if one not found
void Create_Hist_File(){
    string fileName = "history.txt";
    int outFd = open( ( (char*) fileName.c_str() ),O_CREAT, 0666); //creates history file if one is not already present
}


vector<string> getTokenVector(string userLine){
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
