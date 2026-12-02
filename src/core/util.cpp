#include "util.h"
#include <iostream>
#include <cstdlib>
using namespace std;

// Primitive helper utilities, clamping, and screen control
int clampInt(int val, int minVal, int maxVal){
    if (val > maxVal){
        return maxVal;
    }
    if (val < minVal){
        return minVal;
    }
    return val;
}
// eg: energy = clampInt(energy + 25, 0, 100) energy defined in main_core file

void trimWhitespace(char* str) { //removes spaces, tabs, nextline char
    int len = 0;
    while (str[len] != '\0'){
        len++;
    }
    while (len > 0 && (str[len-1] == ' ' || str[len - 1] == '\n' || str[len-1] == '\t' || str[len - 1] == '\r' )){
        str[len-1] = '\0'; //sets last character to null terminator
        len--;
    }
}

bool stringEquals(const char* a, const char* b){
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0'){
        if (a[i] != b[i])
            {return false;}
        i++;}

    return a[i] == b[i];

}

void printHeader(const char* title) {   //prints title between two lines of ***
    cout << "*****************************" << endl;
    cout << "   " << title << endl;
    cout << "*****************************" << endl;
}

void clearScreen(){
    #ifdef _WIN32  //# means that is preprocessor. it is handled b4 compiler acts. this says if _WIN32 is defined (to check if it is a window operating system bcz cls is the command for window)
        system("cls"); //system() gives the command to the operating system. cls here means to wipe the screen
    #else
        system("clear"); //command for linux
    #endif
}





