#include <iostream>
#include <queue>
#include <string>
#include <vector>

using namespace std;

struct Node {
    string name;
    Node *left, *right;
    Node(string x) : name(x), left(nullptr), right(nullptr) {}
};

Node* insert(Node* r, const string& x) {
    if (!r) return new Node(x);
    if (x < r->name)
        r->left = insert(r->left, x);
    else if (x > r->name)
        r->right = insert(r->right, x);
    return r;
}

void pre(Node* r) {
    if (!r) return;
    cout << r->name << " ";
    pre(r->left);
    pre(r->right);
}

void in(Node* r) {
    if (!r) return;
    in(r->left);
    cout << r->name << " ";
    in(r->right);
}

void post(Node* r) {
    if (!r) return;
    post(r->left);
    post(r->right);
    cout << r->name << " ";
}

void level(Node* r) {
    if (!r) return;
    queue<Node*> q;
    q.push(r);
    while (!q.empty()) {
        Node* p = q.front();
        q.pop();
        cout << p->name << " ";
        if (p->left) q.push(p->left);
        if (p->right) q.push(p->right);
    }
}

void freeTree(Node* r) {
    if (!r) return;
    freeTree(r->left);
    freeTree(r->right);
    delete r;
}

int main() {
    Node* root = nullptr;
    priority_queue<int, vector<int>, greater<int>> tasks;
    int ch, t;
    string name;

    do {
        cout << "\n1. Add file/folder\n"
             << "2. Show traversals\n"
             << "3. Add task priority\n"
             << "4. Process next task\n"
             << "5. Exit\n"
             << "Choice: ";
        
        if (!(cin >> ch)) {
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }

        if (ch == 1) {
            cout << "Name: ";
            getline(cin >> ws, name); // Handles spaces safely
            root = insert(root, name);
        } else if (ch == 2) {
            cout << "Preorder:    "; pre(root);
            cout << "\nInorder:     "; in(root);
            cout << "\nPostorder:   "; post(root);
            cout << "\nLevel order: "; level(root);
            cout << "\n";
        } else if (ch == 3) {
            cout << "Priority number: ";
            cin >> t;
            tasks.push(t);
        } else if (ch == 4) {
            if (tasks.empty()) {
                cout << "No tasks\n";
            } else {
                cout << "Next task: " << tasks.top() << "\n";
                tasks.pop();
            }
        }
    } while (ch != 5);

    freeTree(root);
    return 0;
}
