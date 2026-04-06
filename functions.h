/***********************************************************
* Name: Rayla Dwight
* Assignment: COSC-2436 Assignment 7 Hash Tables
* Purpose: Header file for the functions module which hosts the
* functions used to test the Hash Table. All directives for the
* testing functions are located here.
***********************************************************/

#ifndef HASHTABLE_TEST_FUNCTIONS_H
#define HASHTABLE_TEST_FUNCTIONS_H

#include "hashtable.h"

#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>

/**************
Print functions
**************/
void printTestHeader(const std::string& testName);
void printSectionHeader(const std::string& sectionName);
void printTestResult(const std::string& testName, bool passed);
void printFailureDetail(const std::string& detail);

/*************************
Linked List test functions
*************************/
// Deterministic tests
void testLinkedListStartsEmpty();
void testLinkedListSingleInsert();
void testLinkedListMultipleInsert();
void testLinkedListGetExistingData();
void testLinkedListGetMissingData();
void testLinkedListRemoveHeadNode();
void testLinkedListRemoveMiddleNode();
void testLinkedListRemoveTailNode();
void testLinkedListRemoveMissingNode();
void testLinkedListCountAccuracy();
void testLinkedListDuplicateHandling();
// Deterministic test runner
void runLinkedListDeterministicTests();
// Randomized test runners
void runLinkedListRandomizedTests();
void testLinkedListRandomizedStress();

/************************
Hash Table test functions
************************/
// Deterministic tests
void testHashTableStartsEmpty();
void testHashTableSingleInsert();
void testHashTableMultipleInsertNoCollision();
void testHashTableCollisionInsert();
void testHashTableGetExistingData();
void testHashTableGetMissingData();
void testHashTableRemoveExistingKey();
void testHashTableRemoveMissingKey();
void testHashTableRemoveFromCollisionChain();
void testHashTableCountAccuracy();
void testHashTableDuplicateHandling();
void testHashTableAnalyze();
// Deterministic test runner
void runHashTableDeterministicTests();
// Random test runners
void runHashTableRandomizedTests();
void testHashTableRandomizedStress();

/****************
Full test runners
****************/
void runLinkedListTests();
void runHashTableTests();
void runAllTests();

#endif //HASHTABLE_TEST_FUNCTIONS_H