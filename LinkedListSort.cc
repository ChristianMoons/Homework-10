/*
 * Christian Moons
 * CS 463 HW 10
 * cmoons G00976552
 * 
 * This is a basic program that generates an array of random numbers
 * It then prints that array, then turns it into a linked list
 * It then uses bubble sort to sort the linked list and then prints it again
 * This should tell me the basics of working with CLIs, functions, classes, objects, pointers, arrays, output, and RNG
*/

//import IO library
#include <iostream>
using namespace std;

//import C++ standard library for random number generation
#include <cstdlib>

//import array library for getting the length of an array
#include <array>

//import string library for converting an integer to a string
#include <string>

//class for an item in a linked list, can't store anything though
class listItem {
    //access specifier for members private outside the class, but allows derived classes to still access them
    protected:
        //a pointer to the next list item
        listItem* nextItem;

    //access specifier for members public outside the class
    public:
        //constructor, just sets the nextItem to null
        listItem() {
            //nullptr can be used in place of NULL to indicate a pointer is null
            //this is safer because NULL can be cast to an integral type
            nextItem = nullptr;
        }

        //method that sets the pointer to the next item
        void setNextItem(listItem* next) {
            nextItem = next;
            //no return statement needed
        }
        
        //method that gets the pointer to the next item
        listItem* getNextItem(){
            return nextItem;
        }
};

//subclass of listItem, intListItem extends it by having a field to store an int
//public allows the fields that were public/protected to stay that way for the derived class
class intListItem : public listItem {
    //with no access specifier, members are by default private to the class
    //it's good practice to declare it explicitly though
    private:
        //an integer for the class to store the number it holds
        int myNumber;
    public:
        //constructor, only point in time the number can be set outside the class as well
        //requires a single argument, the integer to set myNumber to
        //: listItem() calls the superclass constructor for the subclass
        intListItem(int number) : listItem(){
            myNumber = number;
        }
        
        //method that returns the number stored
        int getNumber(){
            return myNumber;
        }
};

//helper function to generate a random int array then return it to the main function
int* randomIntArray(int size) {
    //arrays could be declared like in C with int[20] randomInts;
    //however doing so makes it a local array only which can't be returned as it is stored on the stack
    //int* randomInts = new int[20] creates a pointer that stores to the heap, but you can't get the length of this
    //doing so with size as input allows it to be declared in memory as a pointer and get its length later
    int* randomInts = new int[size];

    //iterate through the array much like in C, including getting the size of the array
    //loops don't require braces for single lines much like in C or Java
    for(int i = 0; i < size; i++)
        randomInts[i] = rand () % 100; //set each index to a random number from 0-99

    //return the random int array
    return randomInts;
}

//helper function to turn an array into a linked list, accepting an argument for the array and returning the list head
intListItem* intArrayToLinkedList(int* intArray, int size) {
    //create a head pointer to return and a currentItem pointer to build the list
    intListItem* head;
    listItem* currentItem;

    //iterate through the integer array
    for(int i = 0; i < size; i++) {
        //special case for the head of the list
        if(i == 0){
            //create a new item in the head of the list to store the number
            head = new intListItem(intArray[i]);
            //set the current item to prepare to add the next item in the list
            currentItem = head;
        }else{
            //create a new item to store a number in the next item of the list
            currentItem->setNextItem(new intListItem(intArray[i]));
            //set the current item pointer to the next item to iterate
            currentItem = currentItem->getNextItem();
        }
    }

    //return the head of the list when done
    return head;
}

//helper function to sort a linked list using bubble sort, returns a new head in case the list head changes
intListItem* sortList(intListItem* head) {
    //set a pointer for tracking the previous item, start it at the head
    intListItem* previous;
    //set a pointer for the next item
    intListItem* next;
    
    //repeatedly go through the list until we find that it is sorted
    bool sorted = false;
    while(!sorted) {
        //mark the list as sorted, we change this if we find it to be false
        sorted = true;
        //reset the previous and next items to the head of the list
        previous = head;
        next = static_cast<intListItem*>(head->getNextItem());
        //static_cast allows me to cast nextItem, normally a listItem, to its derived class intListItem
        //thus it lets me store its pointer into the currentItem pointer which is an intListItem pointer
        //you have to be careful with static_cast not to cast things incorrectly as the programmer though

        //run until we get to the end of the list
        while(next != nullptr) {
            //special case for the head of the list
            //check if the current pointers mean we are checking the head of the list
            if(previous == head && next == head->getNextItem()){
                //if the head is more than its next item
                if(head->getNumber() > static_cast<intListItem*>(head->getNextItem())->getNumber()){
                    //we are not sorted
                    sorted = false;
                    //swap the head and the next item
                    head->setNextItem(next->getNextItem());
                    next->setNextItem(head);
                    head = next;
                    previous = head;
                    //set the next pointer to the next item, it'll get moved again later
                    next = static_cast<intListItem*>(head->getNextItem());
                }
                //set the next pointer to the next item, keeping previous the same
                next = static_cast<intListItem*>(next->getNextItem());
                //skip the rest of the loop
                continue;
            //if the current item is more than the next item
            } else if(static_cast<intListItem*>(previous->getNextItem())->getNumber() > next->getNumber()){
                sorted = false;
                //swap the current item and the next item
                previous->getNextItem()->setNextItem(next->getNextItem());
                next->setNextItem(previous->getNextItem());
                previous->setNextItem(next);
            }
            //move the next and previous pointers to their respective next items in the list
            next = static_cast<intListItem*>(next->getNextItem());
            previous = static_cast<intListItem*>(previous->getNextItem());
        }
    }

    return head;
} 

//helper function to turn the numbers in the linked list into a string
string linkedListToString(intListItem* head) {
    //set a pointer to the head
    intListItem* currentItem = head;
    //create an empty string to build from each item in the linked list
    string outputString = "";
    
    //while the currentItem pointer is not null
    while(currentItem) {
        //+ concatenates strings while to_string takes the integer returned by getNumber() and returns a string
        //+= still allows for adding and then setting much like integers
        //currentItem being a pointer uses -> instead of . to call a function similar to C
        outputString += " " + to_string(currentItem->getNumber());

        //set the pointer to current item to the next item in the list to iterate through it
        currentItem = static_cast<intListItem*>(currentItem->getNextItem());
    }

    //return the output string
    return outputString;
}

//helper function to recursively delete a linked list for memory management
//not that we need to manage it in this small program, but it's good practice like in C
//like C and unlike Java, C++ does not have automatic garbage collection
void deleteList(listItem* head) {
    //recursion occurs here, if the current item has a next item, delete that first
    if(head->getNextItem())
        deleteList(head->getNextItem());
    //delete the item
    delete head;
}

//main function
//int argc, char *argv[] can be omitted if there are no command line arguments
int main(int argc, char *argv[]) {
    //declare the size of the array ahead of time, default to 20
    int arraySize = 20;

    //if there was a command line argument for array size, use it, otherwise keep the default
    //the try block will catch any exception thrown by stoi()
    try{
        if(argc > 1)
            //stoi converts a string to an integer, throwing an exception if no integer could be found
            if(stoi(argv[1]) > 0)
                arraySize = stoi(argv[1]);
    }
    //we don't really need to do anything if stoi threw an exception, so just catch it and keep going
    catch(exception e){}

    //set a seed for random numbers as the current time so we get different numbers each run
    srand(time(0));

    //use the helper function to initialize the array as a set of random ints
    int* intArray = randomIntArray(arraySize);

    //print out the original array for comparison
    cout << "Original array: ";
    for(int i = 0; i < arraySize; i++)
        //you can write ints directly to standard output
        //extra << indicates to write the next item in turn
        cout << intArray[i] << " ";

    //convert the array into a linked list
    intListItem* head = intArrayToLinkedList(intArray, arraySize);

    //deletes the intArray now that we are done with it and no longer need the pointer
    delete intArray;
    
    //sort the list using bubble sort
    head = sortList(head);

    //print out the final sorted linked list, with a new line first
    cout << "\nSorted list:   " << linkedListToString(head);

    //delete the list now that we are done with it
    deleteList(head);

    //return with status code 0
    return 0;
}