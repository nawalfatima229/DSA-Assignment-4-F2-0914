
#include <iostream>
#include <ctime>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
};

class BST {
private:
    Node* root;

    Node* insertNode(Node* node, int value) {
        if (node == NULL) {
            Node* newNode = new Node;
            newNode->data = value;
            newNode->left = NULL;
            newNode->right = NULL;
            return newNode;
        }

        if (value < node->data)
            node->left = insertNode(node->left, value);
        else if (value > node->data)
            node->right = insertNode(node->right, value);

        return node;
    }

    void inorder(Node* node) {
        if (node != NULL) {
            inorder(node->left);
            cout << node->data << " ";
            inorder(node->right);
        }
    }

    void preorder(Node* node) {
        if (node != NULL) {
            cout << node->data << " ";
            preorder(node->left);
            preorder(node->right);
        }
    }

    void postorder(Node* node) {
        if (node != NULL) {
            postorder(node->left);
            postorder(node->right);
            cout << node->data << " ";
        }
    }

    Node* searchNode(Node* node, int key) {
        if (node == NULL || node->data == key)
            return node;

        if (key < node->data)
            return searchNode(node->left, key);

        return searchNode(node->right, key);
    }

    Node* findMin(Node* node) {
        while (node != NULL && node->left != NULL)
            node = node->left;

        return node;
    }

    Node* findMax(Node* node) {
        while (node != NULL && node->right != NULL)
            node = node->right;

        return node;
    }

    Node* deleteNode(Node* node, int key) {
        if (node == NULL)
            return NULL;

        if (key < node->data)
            node->left = deleteNode(node->left, key);

        else if (key > node->data)
            node->right = deleteNode(node->right, key);

        else {
            if (node->left == NULL) {
                Node* temp = node->right;
                delete node;
                return temp;
            }

            if (node->right == NULL) {
                Node* temp = node->left;
                delete node;
                return temp;
            }

            // Replace with inorder successor
            Node* temp = findMin(node->right);
            node->data = temp->data;
            node->right = deleteNode(node->right, temp->data);
        }

        return node;
    }

    int height(Node* node) {
        if (node == NULL)
            return -1;

        int leftHeight = height(node->left);
        int rightHeight = height(node->right);

        return 1 + (leftHeight > rightHeight ?
                    leftHeight : rightHeight);
    }

    void destroy(Node* node) {
        if (node != NULL) {
            destroy(node->left);
            destroy(node->right);
            delete node;
        }
    }

public:
    BST() {
        root = NULL;
    }

    void insert(int value) {
        root = insertNode(root, value);
        cout << "Inserted: " << value << endl;
    }

    void displayTraversals() {
        cout << "\nInorder: ";
        inorder(root);

        cout << "\nPreorder: ";
        preorder(root);

        cout << "\nPostorder: ";
        postorder(root);

        cout << endl;
    }

    void search(int key) {
        if (searchNode(root, key) != NULL)
            cout << key << " FOUND in BST.\n";
        else
            cout << key << " NOT FOUND in BST.\n";
    }

    void showMinMax() {
        Node* minimum = findMin(root);
        Node* maximum = findMax(root);

        if (minimum != NULL && maximum != NULL) {
            cout << "Minimum value: " << minimum->data << endl;
            cout << "Maximum value: " << maximum->data << endl;
        }
    }

    void showHeight() {
        cout << "Tree Height (edges): "
             << height(root) << endl;
    }

    void deleteKey(int key) {
        root = deleteNode(root, key);
        cout << "Deleted key: " << key << endl;
    }

    ~BST() {
        destroy(root);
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

    BST tree;

    int keys[10] = {
        14, 27, 40, 53, 66,
        79, 92, 5, 18, 31
    };

    cout << "\n--- INSERTING 10 KEYS ---\n";

    for (int i = 0; i < 10; i++)
        tree.insert(keys[i]);

    cout << "\n--- TREE TRAVERSALS ---\n";
    tree.displayTraversals();

    cout << "\n--- SEARCH KEY_5 ---\n";
    tree.search(79);

    cout << "\n--- MINIMUM AND MAXIMUM ---\n";
    tree.showMinMax();

    cout << "\n--- TREE HEIGHT ---\n";
    tree.showHeight();

    cout << "\n--- DELETE ROOT KEY_0 (14) ---\n";
    tree.deleteKey(14);

    cout << "\n--- TRAVERSALS AFTER DELETION ---\n";
    tree.displayTraversals();

    cout << "\n--- FINAL TREE HEIGHT ---\n";
    tree.showHeight();

    return 0;
}
