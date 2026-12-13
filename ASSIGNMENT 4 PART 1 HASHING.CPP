
#include <iostream>
#include <string>
#include <ctime>
using namespace std;

const int SIZE = 15;
const int N = 10;

string places[N] = {
    "Home of NAWAL FATIMA",
    "Jihaz Chowk",
    "Jinnah Bazar",
    "Haripur Bus Stand",
    "Haripur Railway Station",
    "DHQ Hospital Haripur",
    "District Courts Haripur",
    "University of Haripur",
    "Central Jail Haripur",
    "Government Postgraduate College Haripur"
};

int hashFunction(string key) {
    int sum = 0;

    for (int i = 0; i < key.length(); i++) {
        sum += (int)key[i];
    }

    return (sum + 14) % SIZE;
}

// Separate Chaining
struct Node {
    string key;
    Node* next;
};

class Chaining {
    Node* table[SIZE];

public:
    Chaining() {
        for (int i = 0; i < SIZE; i++)
            table[i] = NULL;
    }

    void insert(string key) {
        int index = hashFunction(key);

        Node* temp = table[index];

        while (temp != NULL) {
            if (temp->key == key) {
                cout << "Duplicate key: " << key << endl;
                return;
            }
            temp = temp->next;
        }

        Node* newNode = new Node;
        newNode->key = key;
        newNode->next = table[index];
        table[index] = newNode;

        cout << key << " inserted at index "
             << index << endl;
    }

    void search(string key) {
        int index = hashFunction(key);
        Node* temp = table[index];

        while (temp != NULL) {
            if (temp->key == key) {
                cout << key << " FOUND at index "
                     << index << endl;
                return;
            }
            temp = temp->next;
        }

        cout << key << " NOT FOUND\n";
    }

    void remove(string key) {
        int index = hashFunction(key);
        Node* temp = table[index];
        Node* previous = NULL;

        while (temp != NULL) {
            if (temp->key == key) {
                if (previous == NULL)
                    table[index] = temp->next;
                else
                    previous->next = temp->next;

                delete temp;
                cout << key << " deleted successfully\n";
                return;
            }

            previous = temp;
            temp = temp->next;
        }

        cout << key << " not found for deletion\n";
    }

    void display() {
        cout << "\n--- SEPARATE CHAINING TABLE ---\n";

        for (int i = 0; i < SIZE; i++) {
            cout << i << " : ";
            Node* temp = table[i];

            while (temp != NULL) {
                cout << "[" << temp->key << "] -> ";
                temp = temp->next;
            }

            cout << "NULL\n";
        }
    }

    ~Chaining() {
        for (int i = 0; i < SIZE; i++) {
            Node* temp = table[i];

            while (temp != NULL) {
                Node* nextNode = temp->next;
                delete temp;
                temp = nextNode;
            }
        }
    }
};

// Linear Probing
class LinearProbing {
    string table[SIZE];
    int state[SIZE]; 
    // 0 = empty, 1 = occupied, 2 = deleted

public:
    LinearProbing() {
        for (int i = 0; i < SIZE; i++) {
            table[i] = "";
            state[i] = 0;
        }
    }

    void insert(string key) {
        int index = hashFunction(key);
        int firstDeleted = -1;

        for (int i = 0; i < SIZE; i++) {
            int pos = (index + i) % SIZE;

            if (state[pos] == 1 && table[pos] == key) {
                cout << "Duplicate key: " << key << endl;
                return;
            }

            if (state[pos] == 2 && firstDeleted == -1)
                firstDeleted = pos;

            if (state[pos] == 0) {
                if (firstDeleted != -1)
                    pos = firstDeleted;

                table[pos] = key;
                state[pos] = 1;

                cout << key << " inserted at index "
                     << pos << endl;
                return;
            }
        }

        if (firstDeleted != -1) {
            table[firstDeleted] = key;
            state[firstDeleted] = 1;
            cout << key << " inserted at index "
                 << firstDeleted << endl;
        }
        else {
            cout << "Hash table is full!\n";
        }
    }

    void search(string key) {
        int index = hashFunction(key);

        for (int i = 0; i < SIZE; i++) {
            int pos = (index + i) % SIZE;

            if (state[pos] == 0)
                break;

            if (state[pos] == 1 && table[pos] == key) {
                cout << key << " FOUND at index "
                     << pos << endl;
                return;
            }
        }

        cout << key << " NOT FOUND\n";
    }

    void remove(string key) {
        int index = hashFunction(key);

        for (int i = 0; i < SIZE; i++) {
            int pos = (index + i) % SIZE;

            if (state[pos] == 0)
                break;

            if (state[pos] == 1 && table[pos] == key) {
                state[pos] = 2;
                table[pos] = "";
                cout << key << " deleted successfully\n";
                return;
            }
        }

        cout << key << " not found for deletion\n";
    }

    void display() {
        cout << "\n--- LINEAR PROBING TABLE ---\n";

        for (int i = 0; i < SIZE; i++) {
            cout << i << " : ";

            if (state[i] == 1)
                cout << table[i];
            else if (state[i] == 2)
                cout << "DELETED";
            else
                cout << "EMPTY";

            cout << endl;
        }
    }
};

void showBanner() {
    time_t now = time(0);
    tm* t = localtime(&now);

    char date[50], clockTime[50];

    strftime(date, sizeof(date), "%d-%m-%Y", t);
    strftime(clockTime, sizeof(clockTime),
             "%I:%M:%S %p", t);

    cout << "========================================\n";
    cout << "             ASSIGNMENT 4\n";
    cout << "Student Name: NAWAL FATIMA\n";
    cout << "Roll Number: F24-0914\n";
    cout << "Date: " << date << endl;
    cout << "Time: " << clockTime << endl;
    cout << "========================================\n";
}

int main() {
    showBanner();

    cout << "\nHASH TABLE SIZE: " << SIZE << endl;
    cout << "HASH FUNCTION: (ASCII Sum + 14) % 15\n";

    cout << "\n--- HASH CALCULATIONS ---\n";

    for (int i = 0; i < N; i++) {
        cout << places[i]
             << " | ASCII Sum: ";

        int sum = 0;

        for (int j = 0; j < places[i].length(); j++)
            sum += (int)places[i][j];

        cout << sum
             << " | Hash Index: "
             << hashFunction(places[i]) << endl;
    }

    Chaining chain;
    LinearProbing linear;

    cout << "\n========== SEPARATE CHAINING ==========\n";

    for (int i = 0; i < N; i++)
        chain.insert(places[i]);

    chain.display();

    cout << "\n--- CHAINING SEARCH ---\n";
    chain.search("Jihaz Chowk");
    chain.search("Unknown Place");

    cout << "\n--- CHAINING DELETION ---\n";
    chain.remove("Jihaz Chowk");
    chain.display();

    cout << "\n========== LINEAR PROBING ==========\n";

    for (int i = 0; i < N; i++)
        linear.insert(places[i]);

    linear.display();

    cout << "\n--- LINEAR PROBING SEARCH ---\n";
    linear.search("Jihaz Chowk");
    linear.search("Unknown Place");

    cout << "\n--- LINEAR PROBING DELETION ---\n";
    linear.remove("Jihaz Chowk");
    linear.display();

    cout << "\n--- LOAD FACTOR ---\n";
    cout << "Initial Load Factor = "
         << N << " / " << SIZE
         << " = " << (float)N / SIZE << endl;

    cout << "\nProgram completed successfully.\n";

    return 0;
}
