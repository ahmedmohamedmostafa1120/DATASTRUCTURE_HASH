#include <iostream>
#include <string>
using namespace std;

class Node {
public:
    int key;
    Node* next;

    Node() {
        key = 0;
        next = NULL;
    }
};

class Hash {
public:
    int size;
    Node** table;

    Hash(int size) {
        this->size = size;
        table = new Node*[size];
        for (int index = 0; index < size; index++)
            table[index] = NULL;
    }

    ~Hash() {
        for (int index = 0; index < size; index++) {
            Node* current = table[index];
            while (current != NULL) {
                Node* temp = current;
                current = current->next;
                delete temp;
            }
        }
        delete[] table;
    }

    int hash(int key) {
        int index = key % size;
        return index < 0 ? index + size : index;
    }

    void insert(int key) {
        int index = hash(key);
        Node* newNode = new Node;
        newNode->key = key;
        newNode->next = table[index];
        table[index] = newNode;
    }

    void display() {
        for (int index = 0; index < size; index++) {
            cout << index << " -> ";
            for (Node* current = table[index]; current != NULL; current = current->next)
                cout << current->key << " ";
            cout << endl;
        }
    }

    bool search(int key) {
        for (Node* current = table[hash(key)]; current != NULL; current = current->next)
            if (current->key == key)
                return true;
        return false;
    }
};

class Node2 {
public:
    string key;
    string value;
    Node2* next;

    Node2(string key, string value) {
        this->key = key;
        this->value = value;
        next = NULL;
    }
};

class Dictionary {
    int size;
    Node2** table;

public:
    Dictionary(int size) {
        this->size = size;
        table = new Node2*[size];
        for (int index = 0; index < size; index++)
            table[index] = NULL;
    }

    ~Dictionary() {
        for (int index = 0; index < size; index++) {
            Node2* current = table[index];
            while (current != NULL) {
                Node2* temp = current;
                current = current->next;
                delete temp;
            }
        }
        delete[] table;
    }

    int hash(string key) {
        unsigned int hashValue = 0;
        for (unsigned char c : key)
            hashValue = hashValue * 31 + c;
        return hashValue % size;
    }

    void insert(string key, string value) {
        int index = hash(key);
        for (Node2* current = table[index]; current != NULL; current = current->next) {
            if (current->key == key) {
                current->value = value;
                return;
            }
        }
        Node2* newNode = new Node2(key, value);
        newNode->next = table[index];
        table[index] = newNode;
    }

    string search(string key) {
        for (Node2* current = table[hash(key)]; current != NULL; current = current->next)
            if (current->key == key)
                return current->value;
        return "Key not found";
    }

    void display() {
        for (int index = 0; index < size; index++) {
            cout << index << ": ";
            for (Node2* current = table[index]; current != NULL; current = current->next)
                cout << "[" << current->key << " : " << current->value << "] -> ";
            cout << "NULL" << endl;
        }
    }
};

int main() {
    cout << "============== Hash Table ==============" << endl;
    Hash h(7);
    int samples[] = {14, 21, 3, 10, 25, 8};
    for (int value : samples)
        h.insert(value);
    h.display();

    int queries[] = {10, 25, 99};
    for (int query : queries)
        cout << query << ": " << (h.search(query) ? "FOUND" : "NOT FOUND") << endl;

    cout << "============== Dictionary ==============" << endl;
    Dictionary dict(8);
    dict.insert("title", "Data Structures");
    dict.insert("author", "Sara");
    dict.insert("year", "2026");

    cout << dict.search("title") << endl;
    cout << dict.search("author") << endl;

    dict.insert("author", "Omar");   // updates the existing value
    cout << dict.search("author") << endl;
    cout << dict.search("price") << endl;   // missing key

    dict.display();
    return 0;
}
