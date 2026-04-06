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
    * @return na : na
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
    * @return na : na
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
    * @return na : na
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
    * @return na : na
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
    * @return na : na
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
    * @return na : na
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
    * @return na : na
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
    * @return na : na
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
    * @return na : na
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
    * @return na : na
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
    * @return na : na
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
    * @return na : na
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
    * @return na : na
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
    * @return na : na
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
    * @return na : na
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
    * @return na : na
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
    * @return na : na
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
    * @return na : na
    * @exception na : na
    * @note Uses a simple vector-based oracle to verify add, delete,
    *       get, exists, isEmpty, and getSize behavior over many operations.
    *************************************************/
    LinkedList list;
    bool passed = true;

    std::vector<int> oracleIds;
    std::vector<std::string> oracleData;

    constexpr int OPERATIONS = 1000;
    int operation = 0;
    int id = 0;
    int expectedSize = 0;
    bool expectedFound = false;
    bool actualFound = false;
    bool actualExists = false;
    bool actualEmpty = false;
    bool addResult = false;
    bool deleteResult = false;
    Data actualData;
    std::string value;
    std::mt19937 rng(static_cast<unsigned int>(std::time(nullptr)));
    std::uniform_int_distribution<int> opDist(0, 2);
    std::uniform_int_distribution<int> idDist(1, 50);

    for (int i = 0; i < OPERATIONS && passed; i++) {
        operation = opDist(rng);
        id = idDist(rng);
        value = "value_" + std::to_string(id);

        int index = -1;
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
// Deterministic tests
void testHashTableStartsEmpty() {
    /*************************************************
    * Tests that a newly constructed HashTable is empty.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Verifies count is zero and getData fails properly.
    *************************************************/
    HashTable table;
    bool passed = true;
    std::string data = "not empty";

    if (table.count() != 0) {
        passed = false;
        printFailureDetail("Expected count to be 0 on new hash table.");
    }

    if (table.getData(1, &data)) {
        passed = false;
        printFailureDetail("Expected getData to fail on empty hash table.");
    }

    if (!data.empty()) {
        passed = false;
        printFailureDetail("Expected missing getData call to clear output string.");
    }

    printTestResult("testHashTableStartsEmpty", passed);
}

void testHashTableSingleInsert() {
    /*************************************************
    * Tests inserting a single entry into the HashTable.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Verifies count and retrieval after one insert.
    *************************************************/
    HashTable table;
    bool passed = true;
    std::string value = "one";
    std::string data;

    if (!table.insert(1, &value)) {
        passed = false;
        printFailureDetail("Expected insert to succeed.");
    }

    if (table.count() != 1) {
        passed = false;
        printFailureDetail("Expected count to be 1 after one insert.");
    }

    if (!table.getData(1, &data)) {
        passed = false;
        printFailureDetail("Expected getData to succeed for inserted id.");
    }

    if (data != "one") {
        passed = false;
        printFailureDetail("Expected retrieved data to be \"one\".");
    }

    printTestResult("testHashTableSingleInsert", passed);
}

void testHashTableMultipleInsertNoCollision() {
    /*************************************************
    * Tests multiple inserts that should not collide.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Uses ids that map to different buckets.
    *************************************************/
    HashTable table;
    bool passed = true;
    std::string v1 = "one";
    std::string v2 = "two";
    std::string v3 = "three";
    std::string data;

    table.insert(1, &v1);
    table.insert(2, &v2);
    table.insert(3, &v3);

    if (table.count() != 3) {
        passed = false;
        printFailureDetail("Expected count to be 3 after three inserts.");
    }

    if (!table.getData(1, &data) || data != "one") {
        passed = false;
        printFailureDetail("Expected id 1 to retrieve \"one\".");
    }

    if (!table.getData(2, &data) || data != "two") {
        passed = false;
        printFailureDetail("Expected id 2 to retrieve \"two\".");
    }

    if (!table.getData(3, &data) || data != "three") {
        passed = false;
        printFailureDetail("Expected id 3 to retrieve \"three\".");
    }

    printTestResult("testHashTableMultipleInsertNoCollision", passed);
}

void testHashTableCollisionInsert() {
    /*************************************************
    * Tests multiple inserts that collide into one bucket.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Uses ids that differ by SIZE to force chaining.
    *************************************************/
    HashTable table;
    bool passed = true;
    std::string v1 = "one";
    std::string v2 = "ten";
    std::string v3 = "nineteen";
    std::string data;

    table.insert(1, &v1);
    table.insert(10, &v2);
    table.insert(19, &v3);

    if (table.count() != 3) {
        passed = false;
        printFailureDetail("Expected count to be 3 after collision inserts.");
    }

    if (!table.getData(1, &data) || data != "one") {
        passed = false;
        printFailureDetail("Expected id 1 to retrieve \"one\" from collision chain.");
    }

    if (!table.getData(10, &data) || data != "ten") {
        passed = false;
        printFailureDetail("Expected id 10 to retrieve \"ten\" from collision chain.");
    }

    if (!table.getData(19, &data) || data != "nineteen") {
        passed = false;
        printFailureDetail("Expected id 19 to retrieve \"nineteen\" from collision chain.");
    }

    printTestResult("testHashTableCollisionInsert", passed);
}

void testHashTableGetExistingData() {
    /*************************************************
    * Tests retrieval of existing data from the HashTable.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Ensures getData returns true and correct data.
    *************************************************/
    HashTable table;
    bool passed = true;
    std::string value = "answer";
    std::string data;

    table.insert(42, &value);

    if (!table.getData(42, &data)) {
        passed = false;
        printFailureDetail("Expected getData to succeed for existing id 42.");
    }

    if (data != "answer") {
        passed = false;
        printFailureDetail("Expected retrieved data to be \"answer\".");
    }

    printTestResult("testHashTableGetExistingData", passed);
}

void testHashTableGetMissingData() {
    /*************************************************
    * Tests retrieval of a missing id from the HashTable.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Ensures getData returns false and clears output string.
    *************************************************/
    HashTable table;
    bool passed = true;
    std::string value = "one";
    std::string data = "not cleared";

    table.insert(1, &value);

    if (table.getData(999, &data)) {
        passed = false;
        printFailureDetail("Expected getData to fail for missing id.");
    }

    if (!data.empty()) {
        passed = false;
        printFailureDetail("Expected missing getData call to clear output string.");
    }

    printTestResult("testHashTableGetMissingData", passed);
}

void testHashTableRemoveExistingKey() {
    /*************************************************
    * Tests removing an existing key from the HashTable.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Verifies count decreases and retrieval fails afterward.
    *************************************************/
    HashTable table;
    bool passed = true;
    std::string value = "seven";
    std::string data = "not cleared";

    table.insert(7, &value);

    if (!table.remove(7)) {
        passed = false;
        printFailureDetail("Expected remove to succeed for existing id.");
    }

    if (table.count() != 0) {
        passed = false;
        printFailureDetail("Expected count to be 0 after removal.");
    }

    if (table.getData(7, &data)) {
        passed = false;
        printFailureDetail("Expected getData to fail for removed id.");
    }

    printTestResult("testHashTableRemoveExistingKey", passed);
}

void testHashTableRemoveMissingKey() {
    /*************************************************
    * Tests removing a key that does not exist.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Verifies remove fails and existing data remains intact.
    *************************************************/
    HashTable table;
    bool passed = true;
    std::string value = "seven";
    std::string data;

    table.insert(7, &value);

    if (table.remove(999)) {
        passed = false;
        printFailureDetail("Expected remove to fail for missing id.");
    }

    if (table.count() != 1) {
        passed = false;
        printFailureDetail("Expected count to remain 1 after failed removal.");
    }

    if (!table.getData(7, &data) || data != "seven") {
        passed = false;
        printFailureDetail("Expected existing id 7 to remain after failed removal.");
    }

    printTestResult("testHashTableRemoveMissingKey", passed);
}

void testHashTableRemoveFromCollisionChain() {
    /*************************************************
    * Tests removing one key from a collision chain.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Verifies other collided keys remain accessible.
    *************************************************/
    HashTable table;
    bool passed = true;
    std::string v1 = "one";
    std::string v2 = "ten";
    std::string v3 = "nineteen";
    std::string data;

    table.insert(1, &v1);
    table.insert(10, &v2);
    table.insert(19, &v3);

    if (!table.remove(10)) {
        passed = false;
        printFailureDetail("Expected remove to succeed for collided key.");
    }

    if (table.count() != 2) {
        passed = false;
        printFailureDetail("Expected count to be 2 after removing one collided key.");
    }

    if (table.getData(10, &data)) {
        passed = false;
        printFailureDetail("Expected removed collided key to be absent.");
    }

    if (!table.getData(1, &data) || data != "one") {
        passed = false;
        printFailureDetail("Expected id 1 to remain after collision-chain removal.");
    }

    if (!table.getData(19, &data) || data != "nineteen") {
        passed = false;
        printFailureDetail("Expected id 19 to remain after collision-chain removal.");
    }

    printTestResult("testHashTableRemoveFromCollisionChain", passed);
}

void testHashTableCountAccuracy() {
    /*************************************************
    * Tests that count remains accurate across operations.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Covers insert and remove combinations.
    *************************************************/
    HashTable table;
    bool passed = true;
    std::string v1 = "one";
    std::string v2 = "two";
    std::string v3 = "three";

    if (table.count() != 0) {
        passed = false;
        printFailureDetail("Expected initial count to be 0.");
    }

    table.insert(1, &v1);
    table.insert(2, &v2);
    table.insert(3, &v3);

    if (table.count() != 3) {
        passed = false;
        printFailureDetail("Expected count to be 3 after three inserts.");
    }

    table.remove(2);

    if (table.count() != 2) {
        passed = false;
        printFailureDetail("Expected count to be 2 after one removal.");
    }

    table.remove(1);
    table.remove(3);

    if (table.count() != 0) {
        passed = false;
        printFailureDetail("Expected count to return to 0 after all removals.");
    }

    printTestResult("testHashTableCountAccuracy", passed);
}

void testHashTableDuplicateHandling() {
    /*************************************************
    * Tests that duplicate ids are rejected.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note insert should return false and not increase count.
    *************************************************/
    HashTable table;
    bool passed = true;
    std::string v1 = "one";
    std::string v2 = "duplicate";
    std::string data;

    if (!table.insert(1, &v1)) {
        passed = false;
        printFailureDetail("Expected first insert to succeed.");
    }

    if (table.insert(1, &v2)) {
        passed = false;
        printFailureDetail("Expected duplicate insert to fail.");
    }

    if (table.count() != 1) {
        passed = false;
        printFailureDetail("Expected count to remain 1 after duplicate insert.");
    }

    if (!table.getData(1, &data) || data != "one") {
        passed = false;
        printFailureDetail("Expected original value to remain after duplicate insert attempt.");
    }

    printTestResult("testHashTableDuplicateHandling", passed);
}

void testHashTableAnalyze() {
    /*************************************************
    * Tests the analyze method using controlled table states.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note This is a visual verification test. PASS means analyze ran.
    *************************************************/
    HashTable balancedTable;
    HashTable collisionTable;
    bool passed = true;

    std::string v1 = "one";
    std::string v2 = "two";
    std::string v3 = "three";
    std::string v4 = "four";
    std::string v5 = "five";

    std::string c1 = "one";
    std::string c2 = "ten";
    std::string c3 = "nineteen";
    std::string c4 = "twenty-eight";

    balancedTable.insert(1, &v1);
    balancedTable.insert(2, &v2);
    balancedTable.insert(3, &v3);
    balancedTable.insert(4, &v4);
    balancedTable.insert(5, &v5);

    collisionTable.insert(1, &c1);
    collisionTable.insert(10, &c2);
    collisionTable.insert(19, &c3);
    collisionTable.insert(28, &c4);

    std::cout << "Balanced table analyze output:" << std::endl;
    balancedTable.analyze();
    std::cout << std::endl;

    std::cout << "Collision-heavy table analyze output:" << std::endl;
    collisionTable.analyze();

    printTestResult("testHashTableAnalyze", passed);
}

void testHashTablePrint() {
    /*************************************************
    * Tests the print method of the HashTable.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note This is a visual verification test. PASS means print ran.
    *************************************************/
    HashTable table;
    bool passed = true;

    std::string v1 = "one";
    std::string v2 = "two";
    std::string v3 = "three";
    std::string v4 = "four";
    std::string v5 = "five";

    table.insert(1, &v1);
    table.insert(10, &v2);   // collision with 1
    table.insert(2, &v3);
    table.insert(7, &v4);
    table.insert(22, &v5);

    std::cout << "Hash table print output:" << std::endl;
    table.print();

    printTestResult("testHashTablePrint", passed);
}

// Deterministic test runner
void runHashTableDeterministicTests() {
    /*************************************************
    * Runs all deterministic HashTable tests.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Executes all explicit HashTable test cases in sequence.
    *************************************************/
    printSectionHeader("HASH TABLE DETERMINISTIC TESTS");

    printTestHeader("testHashTableStartsEmpty");
    testHashTableStartsEmpty();

    printTestHeader("testHashTableSingleInsert");
    testHashTableSingleInsert();

    printTestHeader("testHashTableMultipleInsertNoCollision");
    testHashTableMultipleInsertNoCollision();

    printTestHeader("testHashTableCollisionInsert");
    testHashTableCollisionInsert();

    printTestHeader("testHashTableGetExistingData");
    testHashTableGetExistingData();

    printTestHeader("testHashTableGetMissingData");
    testHashTableGetMissingData();

    printTestHeader("testHashTableRemoveExistingKey");
    testHashTableRemoveExistingKey();

    printTestHeader("testHashTableRemoveMissingKey");
    testHashTableRemoveMissingKey();

    printTestHeader("testHashTableRemoveFromCollisionChain");
    testHashTableRemoveFromCollisionChain();

    printTestHeader("testHashTableCountAccuracy");
    testHashTableCountAccuracy();

    printTestHeader("testHashTableDuplicateHandling");
    testHashTableDuplicateHandling();

    printTestHeader("testHashTableAnalyze");
    testHashTableAnalyze();

    printTestHeader("testHashTablePrint");
    testHashTablePrint();
}

// Randomized tests
void runHashTableRandomizedTests() {
    /*************************************************
    * Runs all randomized HashTable tests.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Executes randomized stress testing for the HashTable.
    *************************************************/
    printSectionHeader("HASH TABLE RANDOMIZED TESTS");

    printTestHeader("testHashTableRandomizedStress");
    testHashTableRandomizedStress();
}

void testHashTableRandomizedStress() {
    /*************************************************
    * Performs randomized stress testing on the HashTable.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Uses a simple vector-based oracle to verify insert, remove,
    *       getData, and count behavior over many operations.
    *************************************************/
    HashTable table;
    bool passed = true;

    std::vector<int> oracleIds;
    std::vector<std::string> oracleData;

    constexpr int OPERATIONS = 1000;
    int operation = 0;
    int id = 0;
    int expectedCount = 0;
    bool expectedFound = false;
    bool insertResult = false;
    bool removeResult = false;
    bool getResult = false;
    std::string value;
    std::string actualData;
    std::mt19937 rng(static_cast<unsigned int>(std::time(nullptr)));
    std::uniform_int_distribution<int> opDist(0, 2);
    std::uniform_int_distribution<int> idDist(1, 50);

    for (int i = 0; i < OPERATIONS && passed; i++) {
        operation = opDist(rng);
        id = idDist(rng);
        value = "value_" + std::to_string(id);

        int index = -1;
        expectedFound = false;

        for (int j = 0; j < static_cast<int>(oracleIds.size()) && !expectedFound; j++) {
            if (oracleIds[j] == id) {
                expectedFound = true;
                index = j;
            }
        }

        if (operation == 0) {
            insertResult = table.insert(id, &value);

            if (!expectedFound) {
                oracleIds.push_back(id);
                oracleData.push_back(value);

                if (!insertResult) {
                    passed = false;
                    printFailureDetail("insert failed when oracle expected success.");
                }
            } else {
                if (insertResult) {
                    passed = false;
                    printFailureDetail("insert succeeded on duplicate id when oracle expected failure.");
                }
            }
        } else if (operation == 1) {
            removeResult = table.remove(id);

            if (expectedFound) {
                oracleIds.erase(oracleIds.begin() + index);
                oracleData.erase(oracleData.begin() + index);

                if (!removeResult) {
                    passed = false;
                    printFailureDetail("remove failed when oracle expected success.");
                }
            } else {
                if (removeResult) {
                    passed = false;
                    printFailureDetail("remove succeeded on missing id when oracle expected failure.");
                }
            }
        } else {
            actualData = "not cleared";
            getResult = table.getData(id, &actualData);

            if (getResult != expectedFound) {
                passed = false;
                printFailureDetail("getData result did not match oracle expectation.");
            }

            if (!expectedFound && !actualData.empty()) {
                passed = false;
                printFailureDetail("Expected missing getData call to clear output string.");
            }

            if (expectedFound && actualData != oracleData[index]) {
                passed = false;
                printFailureDetail("getData returned incorrect string data.");
            }
        }

        expectedCount = static_cast<int>(oracleIds.size());

        if (table.count() != expectedCount) {
            passed = false;
            printFailureDetail("count did not match oracle size.");
        }
    }

    printTestResult("testHashTableRandomizedStress", passed);
}

/********************
Condensed test runner
********************/
void runAllTests() {
    /*************************************************
    * Runs the full test suite for the assignment.
    *
    * @param na : na
    * @return na : na
    * @exception na : na
    * @note Executes LinkedList and HashTable deterministic
    *       and randomized tests in sequence.
    *************************************************/
    printSectionHeader("BEGINNING FULL TEST SUITE");

    runLinkedListDeterministicTests();
    runLinkedListRandomizedTests();
    runHashTableDeterministicTests();
    runHashTableRandomizedTests();

    printSectionHeader("END OF TEST SUITE");
}