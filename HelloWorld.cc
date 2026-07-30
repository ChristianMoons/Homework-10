/*
 * Christian Moons
 * CS 463 HW 10
 * cmoons G00976552
*/

//preprocssing to include the IO library, does not always have .h like in C
#include <iostream>
//imports the related functions of the namespace, in this case the namespace is std.
using namespace std;

//main function to execute the program, idented but C++ is not a whitespace language
int main() {
    //cout is the console output, from the namespace std
    //the double arrows denote outputting the string "Hello World" to there
    cout << "Hello World";
    
    //std::cout is another way to denote console output
    //by noting the namespace and then the console output object
    
    //return to exit the program, must have an int to show exit status    
    return 0;
}

//Needs to be built like a c program, can be done in one command line for this single file
//g++ HelloWorld.cc -o HelloWorld
//The above will create an exe named "HelloWorld.exe" to run
//.\HelloWorld
//The above will run the exe