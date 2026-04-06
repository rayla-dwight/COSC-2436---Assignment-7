/***********************************************************
* Name: Rayla Dwight
* Assignment: COSC-2436 Assignment 7 Hash Tables
* Purpose: Header file for the hashtable ADT module which hosts the
* functions create, modify, and access the Hash Table. All directives for the
* functions are located here.
***********************************************************/

#ifndef CLASSES_HASHTABLE_H
#define CLASSES_HASHTABLE_H

#include "linkedlist.h"

#define SIZE 9

class HashTable {

    public:
    /************************
    Constructor/Deconstructor
    ************************/
    explicit HashTable();

    /****************
    Getters/Accessors
    ****************/
    bool getData(int, std::string*) const;
    int count() const;

    /***************
    Setters/Mutators
    ***************/
    bool insert(int, std::string*);
    bool remove(int);

    /***************
    Print Methods
    ***************/
    void analyze();
    void print() const;

    private:
    /****************
    Getters/Accessors
    ****************/
    void getStats(int* smallest, int* largest, int* emptyCount, int* average);

    /***************
    Setters/Mutators
    ***************/
    int hash(int) const;

    /*********
    Attributes
    *********/
    LinkedList list[SIZE];
};

#endif //CLASSES_HASHTABLE_H