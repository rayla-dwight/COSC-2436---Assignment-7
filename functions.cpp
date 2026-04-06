/***********************************************************
* Name: Rayla Dwight
* Assignment: COSC-2436 Assignment 7 Hash Tables
* Purpose: Source file for the functions module which hosts the
* functions used to test the Hash Table. All the testing functions
* are located here.
***********************************************************/

#include "functions.h"

/************************
Printing helper functions
************************/
void printTestHeader(const std::string& testName) {
    /*************************************************
    * Prints a formatted header for an individual test.
    *
    * @param testName : the name of the test being executed
    * @return (void) : na
    * @exception na : na
    * @note Provides clear visual separation between tests.
    *************************************************/
    std::cout << std::endl;
    std::cout << "--------------------------------------------------" << std::endl;
    std::cout << testName << std::endl;
    std::cout << "--------------------------------------------------" << std::endl;
}

void printSectionHeader(const std::string& sectionName) {
    /*************************************************
    * Prints a formatted header for a section of tests.
    *
    * @param sectionName : the name of the test section
    * @return (void) : na
    * @exception na : na
    * @note Used to group related tests together (e.g., LinkedList, HashTable).
    *************************************************/
    std::cout << std::endl;
    std::cout << "==================================================" << std::endl;
    std::cout << sectionName << std::endl;
    std::cout << "==================================================" << std::endl;
}

void printTestResult(const std::string& testName, bool passed) {
    /*************************************************
    * Prints the result of a test as PASS or FAIL.
    *
    * @param testName : the name of the test being reported
    * @param passed : boolean indicating whether the test passed
    * @return (void) : na
    * @exception na : na
    * @note Keeps output concise and standardized for all tests.
    *************************************************/
    if (passed) {
        std::cout << "[PASS] " << testName << std::endl;
    } else {
        std::cout << "[FAIL] " << testName << std::endl;
    }
}

void printFailureDetail(const std::string& detail) {
    /*************************************************
    * Prints detailed information about a test failure.
    *
    * @param detail : a descriptive message explaining the failure
    * @return (void) : na
    * @exception na : na
    * @note Intended to be used immediately after a failed condition for clarity.
    *************************************************/
    std::cout << "       " << detail << std::endl;
}

void testLinkedListStartsEmpty() {
    /*************************************************
    * Tests that a newly constructed LinkedList is empty.
    *
    * @param na : na
    * @return (void) : na
    * @exception na : na
    * @note Verifies size is zero and getNode fails properly.
    *************************************************/
    LinkedList list;
    bool passed = true;
    Data data;

    if (list.getSize() != 0) {
        passed = false;
        printFailureDetail("Expected size 0 on new list.");
    }

    if (list.getNode(1, &data)) {
        passed = false;
        printFailureDetail("Expected getNode to fail on empty list.");
    }

    printTestResult("testLinkedListStartsEmpty", passed);
}

void testLinkedListSingleInsert() {
    /*************************************************
    * Tests inserting a single node into the LinkedList.
    *
    * @param na : na
    * @return (void) : na
    * @exception na : na
    * @note Verifies size and retrieval after one insert.
    *************************************************/
    LinkedList list;
    bool passed = true;
    Data data;
    std::string value = "one";

    if (!list.addNode(1, &value)) {
        passed = false;
        printFailureDetail("Expected addNode to succeed.");
    }

    if (list.getSize() != 1) {
        passed = false;
        printFailureDetail("Expected size to be 1.");
    }

    if (!list.getNode(1, &data) || data.data != "one") {
        passed = false;
        printFailureDetail("Expected to retrieve inserted value.");
    }

    printTestResult("testLinkedListSingleInsert", passed);
}

void testLinkedListMultipleInsert() {
    /*************************************************
    * Tests inserting multiple nodes into the LinkedList.
    *
    * @param na : na
    * @return (void) : na
    * @exception na : na
    * @note Verifies all nodes exist and size is correct.
    *************************************************/
    LinkedList list;
    bool passed = true;
    Data data;

    std::string v1 = "one";
    std::string v2 = "two";
    std::string v3 = "three";

    list.addNode(1, &v1);
    list.addNode(2, &v2);
    list.addNode(3, &v3);

    if (list.getSize() != 3) {
        passed = false;
        printFailureDetail("Expected size to be 3.");
    }

    if (!list.getNode(1, &data) || data.data != "one") passed = false;
    if (!list.getNode(2, &data) || data.data != "two") passed = false;
    if (!list.getNode(3, &data) || data.data != "three") passed = false;

    printTestResult("testLinkedListMultipleInsert", passed);
}