/* *************************************************
*  Name: Alexander Katrompas
*  Singly linked list class definition
************************************************* */

#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include <iostream>
#include <string>

struct Data {
/************************************************
 * @brief Data structure to hold the data for each node in the linked list.
 * @param id : an integer identifier for the data
 * @param data : a string to hold the actual data
 ************************************************/
    int id;
    std::string data;
};

struct Node {
/*****************************************
 * @brief Node structure to represent each node in the linked list.
 * @param data : a Data structure to hold the data for the node
 * @param next : a pointer to the next node in the linked list
 * @param prev : a pointer to the previous node in the linked list (for doubly linked list)
 *****************************************/
    Data data;
    Node *next;
};

class LinkedList {

public:
/**********************
* Constructors/Destructor
***********************/
    LinkedList(); // Default constructor
    ~LinkedList(); // Destructor

/**********************
* Getters/Accessors
***********************/
    int getSize() const;
    bool isEmpty() const;
    bool exists(int) const;
    bool getNode(int, Data*) const;

/**********************
* Setters/Mutators
***********************/
    void clear();
    bool addNode(int, std::string*);
    bool deleteNode(int);

/**********************
* Printing Methods
***********************/
    void print() const;

private:

/**********************
* Methods
***********************/

static Node* createNode(int, std::string*);
bool findNode(int, Node**, Node**) const;

/**********************
* Attributes
***********************/
    Node *head; // Pointer to the head of the linked list
    Node *tail; // Pointer to the tail of the linked list
    int size; // Size of the linked list

};

#endif //LINKEDLIST_H
