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

using namespace std;

//Prototypes
bool validCMD(string);
bool contained(string, string);

int main(){

     char cwd[1024];
   
    while(true){ //Infinite Loop for terminal
        string userInput;
        cout << "calzone@eStout-ComputerName:$ ";
        getline(cin, userInput);

        if(userInput == "exit"){
            exit(0);
        }
        else if(userInput == "pwd"){
            string currdir = getcwd(cwd, sizeof(cwd));
            cout<<currdir<<endl;
            
        }
        //tokenize
        //validate cmd
        //run cmd
    }
}

bool contained(string target, string substring){
    return target.find(substring) != string::npos;
}//end of contained


bool validCMD(string cmd){
    ifstream inFile;
    string input;
    inFile.open("validCMD.txt");

    //getting first line to check for "./" operation
    getline(inFile, input);
    if(contained(cmd, input)){
	    inFile.close();
        return true;
    }

    //continue reading normally
    while(getline(inFile, input)){
	    if(cmd == input){
		    inFile.close();
		    return true;
	    }
    }
    inFile.close();
    return false;
}//end of validCMD
