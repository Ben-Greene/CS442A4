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
string getSpecialStatus(string);

int main(){

     char cwd[1024];
   
    while(true){ //Infinite Loop for terminal
        string userInput;
        cout << "calzone@eStout-ComputerName:$ ";
        getline(cin, userInput);
        vector<string> cmdTokens = getTokenVector(userInput);

        if(userInput == "exit"){
            exit(0);
        } 

        //Check for STDIn and STDOut Redirection


        if(userInput == "pwd"){
            string currdir = getcwd(cwd, sizeof(cwd));
            cout<<currdir<<endl; 
        } else { //execvp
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

string getSpecialStatus(string cmd){
vector<string> tmpVec = getTokenVector(cmd);
for(int i = 0; i < tmpVec.size(); i++){
if(tmpVec[i] == "|"){
return "| found in position " + to_string(i) + ", No <, No >\n";
}
if(tmpVec[i] == "<"){
return "No |, < found in position " + to_string(i) + ", No >\n";
}
if(tmpVec[i] == ">"){
return "No |, No <, > found in position " + to_string(i) + "\n";
}
}//end of for loop
return "No |, No <, No >\n";
}//end of getSpecialStatus
