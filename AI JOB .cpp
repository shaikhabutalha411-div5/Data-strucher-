
#include <iostream>
#include <string>
#include <queue>
#include <utility>
using namespace std;

struct Candidate {
    int id, score;
    string name;
    Candidate *left, *right;
};

Candidate* insert(Candidate* root, int id, string name, int score) {
    if (root == nullptr) {
        return new Candidate{id, score, name, nullptr, nullptr};
    }

    if (id < root->id) {
        root->left = insert(root->left, id, name, score);
    }
    else if (id > root->id) {
        root->right = insert(root->right, id, name, score);
    }
    else {
        cout << "Candidate ID already exists!\n";
    }

    return root;
}

void inorder(Candidate* root) {
    if (root != nullptr) {
        inorder(root->left);
        cout << root->id << " " << root->name
             << " " << root->score << "\n";
        inorder(root->right);
    }
}

void preorder(Candidate* root) {
    if (root != nullptr) {
        cout << root->id << " ";
        preorder(root->left);
        preorder(root->right);
    }
}

void postorder(Candidate* root) {
    if (root != nullptr) {
        postorder(root->left);
        postorder(root->right);
        cout << root->id << " ";
    }
}

void levelOrder(Candidate* root) {
    if (root == nullptr) return;

    queue<Candidate*> q;
    q.push(root);

    while (!q.empty()) {
        Candidate* current = q.front();
        q.pop();

        cout << current->id << " ";

        if (current->left != nullptr)
            q.push(current->left);

        if (current->right != nullptr)
            q.push(current->right);
    }
}

int main() {
    Candidate* root = nullptr;

    priority_queue<pair<int, string>> ranking;

    int choice, id, score;
    string name;

    do {
        cout << "\n1. Add Candidate";
        cout << "\n2. Display Inorder";
        cout << "\n3. Add Interview Score";
        cout << "\n4. Top Ranked Candidate";
        cout << "\n5. Show All Traversals";
        cout << "\n6. Exit";
        cout << "\nEnter Choice: ";

        cin >> choice;

        if (choice == 1) {
            cout << "Enter ID, Name and Skill Score: ";
            cin >> id >> name >> score;

            root = insert(root, id, name, score);
        }
        else if (choice == 2) {
            cout << "\nCandidate Records:\n";
            inorder(root);
        }
        else if (choice == 3) {
            cout << "Enter Name and Interview Score: ";
            cin >> name >> score;

            ranking.push({score, name});
            cout << "Interview score added successfully!\n";
        }
        else if (choice == 4) {
            if (ranking.empty()) {
                cout << "No interview scores available.\n";
            }
            else {
                cout << "Top Ranked Candidate: "
                     << ranking.top().second
                     << " | Score: "
                     << ranking.top().first << "\n";
            }
        }
        else if (choice == 5) {
            cout << "\nPreorder: ";
            preorder(root);

            cout << "\nInorder:\n";
            inorder(root);

            cout << "Postorder: ";
            postorder(root);

            cout << "\nLevel Order: ";
            levelOrder(root);

            cout << "\n";
        }
        else if (choice != 6) {
            cout << "Invalid choice!\n";
        }

    } while (choice != 6);

    cout << "Program ended.\n";

    return 0;
}
