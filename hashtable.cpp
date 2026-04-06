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
    * @exception : na
    * @return (bool) : true if the id was found and data was retrieved, false otherwise
    * @note If the id is not found, the provided string is set to an empty string.
    *************************************************/
    bool success = false;

    if (data != nullptr) {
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
    * @exception : na
    * @return (int) : the total number of nodes across all linked list buckets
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

/*************************************
Private Methods
*************************************/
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
