/***********************************************************
* Name: Rayla Dwight
* Assignment: COSC-2436 Assignment 7 Hash Tables
* Purpose: Source file for the hashtable ADT module which hosts the
* functions create, modify, and access the Hash Table. All functions
* for the Hash Table are located here.
***********************************************************/

#include "hashtable.h"

/*********************
Constructor/Destructor
*********************/
HashTable::HashTable() {
    /****************************************************************
    Constructor for HashTable. It automatically initializes the nine linked
    lists for the list attribute.

    @param na : na
    @return na : na
    @exception na : na
    @note When the constructor completes, the object is fully
          ready for use. No further set-up needed.
    *****************************************************************/
}

/*************************************
Public Methods
*************************************/
/****************
Getters/Accessors
****************/
bool HashTable::getData(int id, std::string* data) const {
    /*************************************************
    * Retrieves the string data associated with a given id.
    *
    * @param id : the integer identifier used to locate the data in the hash table
    * @param data : a pointer to a string where the retrieved data will be stored if found
    * @return (bool) : true if the id was found and data was retrieved, false otherwise
    * @exception na : na
    * @note If the id is not found, the provided string is set to an empty string.
    *************************************************/
    bool success = false;

    if (id > 0 && data != nullptr) {
        int index = hash(id);

        Data temp;

        if (list[index].getNode(id, &temp)) {
            *data = temp.data;
            success = true;
        } else {
            *data = "";
        }
    }

    return success;
}

int HashTable::count() const {
    /*************************************************
    * Counts the total number of entries currently stored in the hash table.
    *
    * @param na : na
    * @return (int) : the total number of nodes across all linked list buckets
    * @exception na : na
    * @note none
    *************************************************/
    int total = 0;

    for (int i = 0; i < SIZE; i++) {
        total += list[i].getSize();
    }

    return total;
}

/****************
Setters/Mutators
****************/
bool HashTable::insert(int id, std::string* data) {
    /*************************************************
    * Inserts a new entry into the hash table.
    *
    * @param (int) id : the integer identifier for the data to be inserted
    * @param (string*) data : a pointer to the string data to be stored in the hash table
    * @return (bool) : true if insertion was successful, false otherwise
    * @exception na : na
    * @note The id must be unique across the entire table and greater than zero.
    *************************************************/
    bool success = false;

    if (id > 0 && data != nullptr) {
        int index = hash(id);
        success = list[index].addNode(id, data);
    }

    return success;
}

bool HashTable::remove(int id) {
    /*************************************************
    * Removes the entry with the given id from the hash table.
    *
    * @param (int) id : the integer identifier of the entry to be removed from the hash table
    * @return (bool) : true if the entry was found and removed, false otherwise
    * @exception na : na
    * @note none
    *************************************************/
    bool success = false;

    if (id > 0) {
        int index = hash(id);
        success = list[index].deleteNode(id);
    }

    return success;
}

/****************
Print Methods
****************/
void HashTable::analyze() const {
    /*************************************************
    * Analyzes the hash table and prints statistics about its bucket distribution.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note The average list size is computed using only non-empty buckets.
    *************************************************/
    int smallest;
    int largest;
    int emptyCount;
    int average;

    getStats(&smallest, &largest, &emptyCount, &average);

    std::cout << "smallest list: " << smallest << " nodes" << std::endl;
    std::cout << "largest list: " << largest << " nodes" << std::endl;
    std::cout << "average list size: " << average << " nodes" << std::endl;
    std::cout << "number of empty table entries: " << emptyCount << std::endl;
}

void HashTable::print() const {
    /*************************************************
    * Prints the contents of the hash table by traversing each bucket.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Each index represents a bucket and displays the ids stored in its linked list.
    *************************************************/
    for (int i = 0; i < SIZE; i++) {
        std::cout << "Index " << i << ": ";
        list[i].print();
    }
}

/*************************************
Private Methods
*************************************/
/****************
Getters/Accessors
****************/
void HashTable::getStats(int* smallest, int* largest, int* emptyCount, int* average) const{
    /*************************************************
    * @Computes statistics about the hash table distribution.
    *
    * @param (int*) smallest : pointer to store the size of the smallest bucket
    * @param (int*) largest : pointer to store the size of the largest bucket
    * @param (int*) emptyCount : pointer to store the number of empty buckets
    * @param (int*) average : pointer to store the average size of non-empty buckets
    * @return na : na
    * @exception na : na
    * @note The average is computed using only non-empty buckets.
    *************************************************/
    int numFilledHashes = 0;
    int totalNodes = 0;

    *smallest = list[0].getSize();
    *largest = list[0].getSize();
    *emptyCount = 0;
    *average = 0;

    for (int i = 0; i < SIZE; i++) {
        int currentSize = list[i].getSize();

        if (currentSize < *smallest) {
            *smallest = currentSize;
        }

        if (currentSize > *largest) {
            *largest = currentSize;
        }

        if (list[i].isEmpty()) {
            (*emptyCount)++;
        } else {
            numFilledHashes++;
            totalNodes += currentSize;
        }
    }

    if (numFilledHashes > 0) {
        *average = totalNodes / numFilledHashes;
    }
}

/****************
Setters/Mutators
****************/
int HashTable::hash(int id) const {
    /****************************************************************
    The hashing function which maps unique integer ids to hash table indeces.

    @param (int) id : the unique integer identifier to be mapped to a hash table index
    @return int : the hash table index
    @exception na : na
    @note guarantees a position between 0 and SIZE - 1
    *****************************************************************/
    return id % SIZE;
}
