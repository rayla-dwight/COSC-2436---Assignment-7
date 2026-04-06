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
