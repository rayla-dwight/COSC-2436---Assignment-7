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

/****************************
Linked List testing functions
****************************/
// Deterministic Tests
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

void testLinkedListGetExistingData() {
    /*************************************************
    * Tests retrieval of existing data from the list.
    *
    * @param na : na
    * @return (void) : na
    * @exception na : na
    * @note Ensures getNode returns true and correct data.
    *************************************************/
    LinkedList list;
    bool passed = true;
    Data data;
    std::string value = "answer";

    list.addNode(42, &value);

    if (!list.getNode(42, &data) || data.data != "answer") {
        passed = false;
        printFailureDetail("Expected correct retrieval of id 42.");
    }

    printTestResult("testLinkedListGetExistingData", passed);
}

void testLinkedListGetMissingData() {
    /*************************************************
    * Tests retrieval of a non-existent id.
    *
    * @param na : na
    * @return (void) : na
    * @exception na : na
    * @note Ensures getNode returns false when id is missing.
    *************************************************/
    LinkedList list;
    bool passed = true;
    Data data;

    if (list.getNode(999, &data)) {
        passed = false;
        printFailureDetail("Expected getNode to fail for missing id.");
    }

    printTestResult("testLinkedListGetMissingData", passed);
}

void testLinkedListRemoveHeadNode() {
    /*************************************************
    * Tests removing the head node of the list.
    *
    * @param na : na
    * @return (void) : na
    * @exception na : na
    * @note Verifies remaining nodes are intact.
    *************************************************/
    LinkedList list;
    bool passed = true;
    Data data;

    std::string v1 = "one";
    std::string v2 = "two";

    list.addNode(1, &v1);
    list.addNode(2, &v2);

    list.deleteNode(1);

    if (list.getSize() != 1) passed = false;
    if (list.getNode(1, &data)) passed = false;
    if (!list.getNode(2, &data)) passed = false;

    printTestResult("testLinkedListRemoveHeadNode", passed);
}

void testLinkedListRemoveMiddleNode() {
    /*************************************************
    * Tests removing a middle node.
    *
    * @param na : na
    * @return (void) : na
    * @exception na : na
    * @note Ensures links remain intact.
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

    list.deleteNode(2);

    if (list.getSize() != 2) passed = false;
    if (list.getNode(2, &data)) passed = false;

    printTestResult("testLinkedListRemoveMiddleNode", passed);
}

void testLinkedListRemoveTailNode() {
    /*************************************************
    * Tests removing the tail node.
    *
    * @param na : na
    * @return (void) : na
    * @exception na : na
    * @note Ensures tail updates correctly.
    *************************************************/
    LinkedList list;
    bool passed = true;
    Data data;

    std::string v1 = "one";
    std::string v2 = "two";

    list.addNode(1, &v1);
    list.addNode(2, &v2);

    list.deleteNode(2);

    if (list.getSize() != 1) passed = false;
    if (list.getNode(2, &data)) passed = false;

    printTestResult("testLinkedListRemoveTailNode", passed);
}

void testLinkedListRemoveMissingNode() {
    /*************************************************
    * Tests removing a node that does not exist.
    *
    * @param na : na
    * @return (void) : na
    * @exception na : na
    * @note Ensures structure is unchanged.
    *************************************************/
    LinkedList list;
    bool passed = true;

    std::string v = "one";
    list.addNode(1, &v);

    list.deleteNode(999);

    if (list.getSize() != 1) {
        passed = false;
        printFailureDetail("Expected size unchanged after removing missing node.");
    }

    printTestResult("testLinkedListRemoveMissingNode", passed);
}

void testLinkedListCountAccuracy() {
    /*************************************************
    * Tests that size remains accurate across operations.
    *
    * @param na : na
    * @return (void) : na
    * @exception na : na
    * @note Covers insert and delete combinations.
    *************************************************/
    LinkedList list;
    bool passed = true;

    std::string v1 = "one";
    std::string v2 = "two";

    list.addNode(1, &v1);
    list.addNode(2, &v2);

    list.deleteNode(1);

    if (list.getSize() != 1) passed = false;

    list.deleteNode(2);

    if (list.getSize() != 0) passed = false;

    printTestResult("testLinkedListCountAccuracy", passed);
}

void testLinkedListDuplicateHandling() {
    /*************************************************
    * Tests that duplicate ids are rejected.
    *
    * @param na : na
    * @return (void) : na
    * @exception na : na
    * @note addNode should return false and not increase size.
    *************************************************/
    LinkedList list;
    bool passed = true;

    std::string v1 = "one";
    std::string v2 = "duplicate";

    list.addNode(1, &v1);

    if (list.addNode(1, &v2)) {
        passed = false;
        printFailureDetail("Expected duplicate insert to fail.");
    }

    if (list.getSize() != 1) {
        passed = false;
        printFailureDetail("Expected size to remain 1 after duplicate insert.");
    }

    printTestResult("testLinkedListDuplicateHandling", passed);
}

// Deterministic tests runner
void runLinkedListDeterministicTests() {
    /*************************************************
    * Runs all deterministic LinkedList tests.
    *
    * @param na : na
    * @return (void) : na
    * @exception na : na
    * @note Executes all explicit LinkedList test cases in sequence.
    *************************************************/
    printSectionHeader("LINKED LIST DETERMINISTIC TESTS");

    printTestHeader("testLinkedListStartsEmpty");
    testLinkedListStartsEmpty();

    printTestHeader("testLinkedListSingleInsert");
    testLinkedListSingleInsert();

    printTestHeader("testLinkedListMultipleInsert");
    testLinkedListMultipleInsert();

    printTestHeader("testLinkedListGetExistingData");
    testLinkedListGetExistingData();

    printTestHeader("testLinkedListGetMissingData");
    testLinkedListGetMissingData();

    printTestHeader("testLinkedListRemoveHeadNode");
    testLinkedListRemoveHeadNode();

    printTestHeader("testLinkedListRemoveMiddleNode");
    testLinkedListRemoveMiddleNode();

    printTestHeader("testLinkedListRemoveTailNode");
    testLinkedListRemoveTailNode();

    printTestHeader("testLinkedListRemoveMissingNode");
    testLinkedListRemoveMissingNode();

    printTestHeader("testLinkedListCountAccuracy");
    testLinkedListCountAccuracy();

    printTestHeader("testLinkedListDuplicateHandling");
    testLinkedListDuplicateHandling();
}

// Randomized tests
void runLinkedListRandomizedTests() {
    /*************************************************
    * Runs all randomized LinkedList tests.
    *
    * @param na : na
    * @return (void) : na
    * @exception na : na
    * @note Executes randomized stress testing for the LinkedList.
    *************************************************/
    printSectionHeader("LINKED LIST RANDOMIZED TESTS");

    printTestHeader("testLinkedListRandomizedStress");
    testLinkedListRandomizedStress();
}

void testLinkedListRandomizedStress() {
    /*************************************************
    * Performs randomized stress testing on the LinkedList.
    *
    * @param na : na
    * @return (void) : na
    * @exception na : na
    * @note Uses a simple vector-based oracle to verify add, delete,
    *       get, exists, isEmpty, and getSize behavior over many operations.
    *************************************************/
    LinkedList list;
    bool passed = true;

    std::vector<int> oracleIds;
    std::vector<std::string> oracleData;

    const int OPERATIONS = 1000;
    int operation = 0;
    int id = 0;
    int index = -1;
    int expectedSize = 0;
    bool expectedFound = false;
    bool actualFound = false;
    bool actualExists = false;
    bool actualEmpty = false;
    bool addResult = false;
    bool deleteResult = false;
    Data actualData;
    std::string value = "";

    for (int i = 0; i < OPERATIONS && passed; i++) {
        operation = rand() % 3;
        id = (rand() % 50) + 1;
        value = "value_" + std::to_string(id);

        index = -1;
        expectedFound = false;
        for (int j = 0; j < static_cast<int>(oracleIds.size()) && !expectedFound; j++) {
            if (oracleIds[j] == id) {
                expectedFound = true;
                index = j;
            }
        }

        if (operation == 0) {
            addResult = list.addNode(id, &value);

            if (!expectedFound) {
                oracleIds.push_back(id);
                oracleData.push_back(value);

                if (!addResult) {
                    passed = false;
                    printFailureDetail("addNode failed when oracle expected success.");
                }
            }
            else {
                if (addResult) {
                    passed = false;
                    printFailureDetail("addNode succeeded on duplicate id when oracle expected failure.");
                }
            }
        }
        else if (operation == 1) {
            deleteResult = list.deleteNode(id);

            if (expectedFound) {
                oracleIds.erase(oracleIds.begin() + index);
                oracleData.erase(oracleData.begin() + index);

                if (!deleteResult) {
                    passed = false;
                    printFailureDetail("deleteNode failed when oracle expected success.");
                }
            }
            else {
                if (deleteResult) {
                    passed = false;
                    printFailureDetail("deleteNode succeeded on missing id when oracle expected failure.");
                }
            }
        }
        else {
            actualFound = list.getNode(id, &actualData);
            actualExists = list.exists(id);

            if (actualFound != expectedFound) {
                passed = false;
                printFailureDetail("getNode result did not match oracle expectation.");
            }

            if (actualExists != expectedFound) {
                passed = false;
                printFailureDetail("exists result did not match oracle expectation.");
            }

            if (expectedFound && actualData.id != id) {
                passed = false;
                printFailureDetail("getNode returned incorrect id.");
            }

            if (expectedFound && actualData.data != oracleData[index]) {
                passed = false;
                printFailureDetail("getNode returned incorrect data.");
            }
        }

        expectedSize = static_cast<int>(oracleIds.size());

        if (list.getSize() != expectedSize) {
            passed = false;
            printFailureDetail("getSize did not match oracle size.");
        }

        actualEmpty = list.isEmpty();

        if (actualEmpty != (expectedSize == 0)) {
            passed = false;
            printFailureDetail("isEmpty did not match oracle empty state.");
        }
    }

    printTestResult("testLinkedListRandomizedStress", passed);
}

/****************************
Hash Table testing functions
****************************/

/****************************
Condensed test runners
****************************/
// Full linked list test runner
void runLinkedListTests() {
    /*************************************************
    * Runs the full LinkedList test suite.
    *
    * @param na : na
    * @return (void) : na
    * @exception na : na
    * @note Executes both deterministic and randomized LinkedList tests.
    *************************************************/
    runLinkedListDeterministicTests();
    runLinkedListRandomizedTests();
}