#include <iostream>
#include <vector>

using namespace std;

//Prototypes
bool validCMD(string);

int main(){
    while(true){ //Infinite Loop for terminal
        string userInput;
        cout << "calzone@eStout-ComputerName:$ ";
        getline(cin, userInput);
        //tokenize
        //validate cmd
        //run cmd
    }
}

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
