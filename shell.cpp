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

using namespace std;

//Prototypes
vector<string> getTokenVector(string);


int main(){

     char cwd[1024]; //initalize char array for working directory
     vector<string> histVec; //store entered values from user into vector
   
    while(true){ //Infinite Loop for terminal
        string userInput;
        cout << "calzone@eStout-ComputerName:$ ";
        getline(cin, userInput);
        vector<string> cmdTokens = getTokenVector(userInput);
        histVec.push_back(userInput);
        
        if(userInput == "exit"){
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

vector<string> getTokenVector(string userLine){
vector<string> tmpVec;

stringstream streamObj = stringstream(userLine);
string currentToken;
while(streamObj >> currentToken){
tmpVec.push_back(currentToken);
}
}

