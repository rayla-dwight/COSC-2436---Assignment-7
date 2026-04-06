/* *************************************************
*  Name: Alexander Katrompas
*  Singly linked list implementation code
************************************************* */

#include "linkedlist.h"

LinkedList::LinkedList() {
/* **************************
* @brief Default constructor for the LinkedList class.
*
* @param na : na
* @exception : na
* @return : void
* @note none
* ****************************/
    head = nullptr;
    size = 0;
}

LinkedList::~LinkedList() {
/*************************************************
* @brief Destructor for the LinkedList class.
*
* @param na : na
* @exception : na
* @return : void
* @note none
*************************************************/
    Node *current = head;
    while (current != nullptr) {
        Node *temp = current;
        current = current->next;
        delete temp;
    }
}

/*************************************************
 * PUBLIC METHODS
*************************************************/

int LinkedList::getSize() const {
/*************************************************
* @brief Getter for the size of the linked list.
*
* @param na : na
* @exception : na
* @return (int) : the size of the linked list
* @note none
*************************************************/
    return size;
}

bool LinkedList::isEmpty() const {
/*************************************************
* @brief Method to check if the linked list is empty.
*
* @param na : na
* @exception : na
* @return (bool) : true if the linked list is empty, false otherwise
* @note none
*************************************************/
    return size == 0;
}

bool LinkedList::exists(int id) const {
/*************************************************
* @brief Method to check if a node with the given id exists in the linked list.
*
* @param id : the id to check for existence in the linked list
* @exception : na
* @return (bool) : true if a node with the given id exists in the linked list, false otherwise
* @note none
*************************************************/
    bool exists = false;
    Node *current = head;
    while (current != nullptr && !exists) {
        if (current->data.id == id) {
            exists = true;
        }
        current = current->next;
    }
    return exists;
}

void LinkedList::print() const {
    /*************************************************
    * @brief Method to print the contents of the linked list.
    *
    * @param na : na
    * @exception : na
    * @return : void
    * @note none
    *************************************************/
    Node *current = head;
    if(head) {
        std::cout << "list: " << current->data.id;
        current = current->next;
        while (current != nullptr) {
            std::cout << "-->" << current->data.id;
            current = current->next;
        }
        std::cout << std::endl;
    } else {
       std::cout << "empty" << std::endl;
    }
}

bool LinkedList::getNode(int id, Data *data) const {
/*************************************************
* @brief Method to get the data of a node with the given id.
*
* @param id : the id of the node to get the data from
* @param data : a pointer to a Data structure to store the data of the node if found
* @exception : na
* @return (bool) : true if a node with the given id was found and the data was stored in the provided Data structure, false otherwise
* @note none
*************************************************/
    bool found = false;
    Node *current = head;
    while (current != nullptr && !found) {
        if (current->data.id == id) {
            *data = current->data;
            found = true;
        }
        current = current->next;
    }
    return found;
}

bool LinkedList::addNode(int id, std::string *info) {
/*************************************************
* @brief Method to add a node to the linked list.
* The new node is added to the end of the linked list.
*
* @param id : the id of the data to be added to the linked list
* @param info : a pointer to the string data to be added to the linked list
* @exception : na
* @return (bool) : true if the node was added successfully, false otherwise
* @note none
*************************************************/
    bool added = false;
    if(id>0 && info!=nullptr && !info->empty() && !exists(id)) {
        // duplicate id's are not allowed, and empty strings are not allowed
        // order does not matter, always store at the tail for simplicity
        Node *newNode = createNode(id, info);
        if (head == nullptr) {
            // If the list is empty, set head and tail to the new node
            head = newNode;
            tail = newNode;
        } else {
            // If the list is not empty, add the new node to the end of the list
            tail->next = newNode;
            tail = newNode;
        }
        size++;
        added = true;
    }
    return added;
}

bool LinkedList::deleteNode(int id) {
    /*************************************************
    * @brief Method to delete a node with the given id from the linked list.
    *
    * @param id : the id of the node to be deleted from the linked list
    * @exception : na
    * @return : void
    * @note none
    *************************************************/
    bool deleted = false;
    Node *prev = nullptr;
    Node *found = nullptr;
    if(findNode(id, &prev, &found)) {
        // at this point we know the node exists,
        // and we have pointers to the previous node and the found node
        if(found == head) {
            head = found->next;
        } else if(found == tail) {
            tail = prev;
            prev->next = nullptr;
        } else {
            prev->next = found->next;
        }
        delete found;
        size--;
        deleted = true;
    }
    return deleted;
}

void LinkedList::clear() {
/*************************************************
* @brief Method to clear the linked list, removing all nodes and resetting the size to 0.
*
* @param na : na
* @exception : na
* @return : void
* @note none
*************************************************/
    Node *temp = nullptr;
    Node *current = head;
    while (current != nullptr) {
        temp = current;
        current = current->next;
        delete temp;
    }
    head = nullptr;
    tail = nullptr;
    size = 0;
}

/*************************************************
 * PRIVATE METHODS
*************************************************/

Node* LinkedList::createNode(int id, std::string *info) {
/*************************************************
* @brief Method to create a new node with the given id and string data.
*
* @param id : the id of the data to be stored in the new node
* @param info : a pointer to the string data to be stored in the new node
* @exception : na
* @return (Node*) : a pointer to the newly created node
* @note none
*************************************************/
    Node *newNode = new Node;
    newNode->data.id = id;
    newNode->data.data = *info;
    newNode->next = nullptr;
    return newNode;
}

bool LinkedList::findNode(int id, Node **prev, Node **foundnode) const {
/*************************************************
* @brief Method to find a node with the given id in the linked list.
*
* @param id : the id of the node to be found in the linked list
* @param prev : a pointer to a pointer to a Node structure to store the pointer to the previous node of the found node if found
* @param foundnode : a pointer to a pointer to a Node structure to store the pointer to the found node if found
* @exception : na
* @return (bool) : true if a node with the given id was found in the linked list, false otherwise

* @note : this gives access to pointers from inside the object,
*         so it should not be published in the public interface,
*         and should only be used internally by the class
*************************************************/
    bool found = false;
    Node *current = head;

    *prev = nullptr;
    *foundnode = nullptr;
    while (current != nullptr && !found) {
        if (current->data.id == id) {
            found = true;
            *foundnode = current;
        } else {
            *prev = current;
            current = current->next;
        }
    }
    return found;
}
