
#include <iostream>
#include <string>
#include <queue>
#include <utility>
using namespace std;

struct Product {
    int id, qty;
    string name;
    Product *left, *right;
};

// Insert product into BST
Product* insert(Product* root, int id, string name, int qty) {
    if (root == nullptr) {
        return new Product{id, qty, name, nullptr, nullptr};
    }

    if (id < root->id) {
        root->left = insert(root->left, id, name, qty);
    }
    else if (id > root->id) {
        root->right = insert(root->right, id, name, qty);
    }
    else {
        cout << "Product ID already exists!\n";
    }

    return root;
}

// Inorder Traversal
void inorder(Product* root) {
    if (root != nullptr) {
        inorder(root->left);
        cout << root->id << " " << root->name
             << " Qty: " << root->qty << "\n";
        inorder(root->right);
    }
}

// Preorder Traversal
void pre(Product* root) {
    if (root != nullptr) {
        cout << root->id << " ";
        pre(root->left);
        pre(root->right);
    }
}

// Postorder Traversal
void post(Product* root) {
    if (root != nullptr) {
        post(root->left);
        post(root->right);
        cout << root->id << " ";
    }
}

// Level Order Traversal
void level(Product* root) {
    if (root == nullptr) return;

    queue<Product*> q;
    q.push(root);

    while (!q.empty()) {
        Product* current = q.front();
        q.pop();

        cout << current->id << " ";

        if (current->left != nullptr)
            q.push(current->left);

        if (current->right != nullptr)
            q.push(current->right);
    }
}

int main() {
    Product* root = nullptr;

    priority_queue<pair<int, int>> urgent;

    int ch, id, qty;
    string name;

    do {
        cout << "\n1. Add Product";
        cout << "\n2. Display Products";
        cout << "\n3. Show Traversals";
        cout << "\n4. Add Restock Request";
        cout << "\n5. Process Urgent Request";
        cout << "\n6. Exit";
        cout << "\nEnter Choice: ";

        cin >> ch;

        if (ch == 1) {
            cout << "Enter Product ID, Name and Quantity: ";
            cin >> id >> name >> qty;

            root = insert(root, id, name, qty);
        }
        else if (ch == 2) {
            cout << "\nProduct Records:\n";
            inorder(root);
        }
        else if (ch == 3) {
            cout << "\nPreorder: ";
            pre(root);

            cout << "\nInorder:\n";
            inorder(root);

            cout << "Postorder: ";
            post(root);

            cout << "\nLevel Order: ";
            level(root);

            cout << "\n";
        }
        else if (ch == 4) {
            cout << "Enter Product ID and Urgency: ";
            cin >> id >> qty;

            urgent.push({qty, id});
            cout << "Restock request added!\n";
        }
        else if (ch == 5) {
            if (urgent.empty()) {
                cout << "No restock requests available.\n";
            }
            else {
                cout << "Restock Product ID: "
                     << urgent.top().second << "\n";

                urgent.pop();
            }
        }
        else if (ch != 6) {
            cout << "Invalid choice!\n";
        }

    } while (ch != 6);

    cout << "Program ended.\n";

    return 0;
}
