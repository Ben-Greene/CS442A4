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

        if(userInput == "exit"){ //exit
            exit(0);
        } else if(userInput == "pwd"){ //pwd
            string currdir = getcwd(cwd, sizeof(cwd));
            cout<<currdir<<endl; 
        } else if((specialPos = findSpecialCharacterPos(cmdTokens)) != -1){ // '>', '<', '|'
            useOperation(cmdTokens, specialPos);
        } else { //execvp
            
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
    if(tokenCMD[specialPos] == ">"){ //REDIRECT OUTPUT
        
    } else if (tokenCMD[specialPos] == "<"){ //REDIRECT INPUT

    } else { //PIPING
        //Convert to C-Strings
        char * args1_cstr[args1.size() + 1];
        char * args2_cstr[args2.size() + 1];

        for(int i = 0; i < args1_cstr.size(); i++){
            args1_cstr[i] = (char*) args1_cstr.c_str();
        }

        for(int i = 0; i < args2_cstr.size(); i++){
            args2_cstr[i] = (char*) args2_cstr.c_str();
        }

    }
}//end of useOperation
