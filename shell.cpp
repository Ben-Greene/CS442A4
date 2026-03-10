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

using namespace std;

vector<string> histVec; //store entered values from user into vector

//Prototypes
vector<string> getTokenVector(string);
void Read_Hist_File();
void Write_Hist_File();
void Create_Hist_File();


int main(){

    char cwd[1024]; //initalize char array for working directory
    Read_Hist_File(); //reads data from history file to history vector

    while(true){ //Infinite Loop for terminal
        string userInput;
        cout << "calzone@eStout-ComputerName:$ ";
        getline(cin, userInput);
        vector<string> cmdTokens = getTokenVector(userInput);
        histVec.push_back(userInput);
        
        if(userInput == "exit"){
            Write_Hist_File();
            exit(0);
        } 

        //Check for STDIn and STDOut Redirection


        if(userInput == "pwd"){ //print working directory
            string currdir = getcwd(cwd, sizeof(cwd));
            cout<<currdir<<endl; 
        }
        if(userInput == "history"){ //print user history
           for(int i = 0; i < histVec.size(); i++){ 
            cout<<i+1<<" "<<histVec[i]<<endl;
           }
        } 
        else { //execvp
            cout << "Running execvp here :)" << endl;
        }

        //Reset the STDIn and STDOut

    }
} //end of main method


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

void Write_Hist_File(){
    fstream historyFile("history.txt");
    if(!historyFile){
        cout<<"File not open"<<endl;
    }

    for(int i=0; i < histVec.size(); i++){
        historyFile << histVec[i] << endl;
    }

    historyFile.close();
}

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

