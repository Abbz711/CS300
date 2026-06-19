//============================================================================
// Name        : ABCU Advising Program.cpp
// Author      : Abby Harlan
// Version     : 1.0
// Copyright   : Copyright  2026 SNHU COCE
// Description : ABCU Course Advising Application
//============================================================================

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

// Course Structure
struct Course {
    string number;
    string name;
    vector<string> prereq;
};

// Node Structure
struct Node {
    Course course;
    Node* left;
    Node* right;

    Node(Course c) : course(c), left(nullptr), right(nullptr) {}
};

// Creation of Binary Search Tree (BST)
class CourseBST {
private:
    Node* root;

    void add(Node* node, Course c) {
        if (c.number < node->course.number) {
            if (node->left == nullptr) node->left = new Node(c);
            else add(node->left, c);
        }
        else {
            if (node->right == nullptr) node->right = new Node(c);
            else add(node->right, c);
        }
    }
// Function inOrderTraversal (Node)
    void inorder(Node* node) {
    	// If the node is null, Return
        if (!node) return;
        // Calls inOrderTraversal(Node.left)
        inorder(node->left);
        // Display the courseNumber
        cout << node->course.number << ", " << node->course.name << endl;
        // Calls inOrderTraversal(Node.right)
        inorder(node->right);
    }

    Course search(Node* node, string num) {
        if (!node) return Course();
        if (node->course.number == num) return node->course;
        if (num < node->course.number) return search(node->left, num);
        return search(node->right, num);
    }

    void destroy(Node* node) {
        if (!node) return;
        destroy(node->left);
        destroy(node->right);
        // destroy node to clear it from memory when program closes
        delete node;
    }

public:
    CourseBST() { root = nullptr; }
    ~CourseBST() { destroy(root); }

    void Insert(Course c) {
        if (!root) root = new Node(c);
        else add(root, c);
    }
// Function to Print All Courses(Tree)
    void PrintAll() {
        cout << "Here is a sample schedule:" << endl;
        // Calls inOrderTraversal at Tree.Root
        inorder(root);
    }

    void PrintCourse(string num) {
        Course c = search(root, num);
        if (c.number == "") {
            cout << "Course not found." << endl;
            return;
        }
        cout << c.number << ", " << c.name << endl;
        cout << "Prerequisites: ";
        if (c.prereq.empty()) {
            cout << "None";
        } else {
        	for (size_t i = 0; i < c.prereq.size(); ++i) {
        	    cout << c.prereq[i];
        	    if (i < c.prereq.size() - 1) {
        	    	cout << ", "; // adds a comma beteen prereq if there is more than one
            }
        }
    cout << endl;
    }
}
};

// Load the CSV file for the courses
void load(string file, CourseBST& tree) {
    ifstream in(file);
    if (!in.is_open()) {
        cout << "Unable to open file." << endl;
        return;
    }

    string line;
    while (getline(in, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        Course c;

        getline(ss, c.number, ',');
        getline(ss, c.name, ',');
        string temp;
         while (getline(ss, temp, ',')) {
             if (!temp.empty()) {
                 c.prereq.push_back(temp); // Fast O(1) insertion
             }
         }

         tree.Insert(c); // Average O(log N) BST insertion
     }

    in.close();
}

// Menu Display and Options
void menu() {
    cout << "Welcome to the course planner." << endl;
    cout << "1. Load Data Structure." << endl;
    cout << "2. Print Course List." << endl;
    cout << "3. Print Course." << endl;
    cout << "9. Exit" << endl;
}

// Main
int main() {
    CourseBST tree;
    int choice = 0;
// Handles invalid character and integer inputs
while (choice != 9) {

    menu();

    cout << "What would you like to do? ";
    cin >> choice;
    cout << endl;

    if (choice == 1) {

        load("CS 300 ABCU_Advising_Program_Input.csv", tree);
    }

    else if (choice == 2) {
        tree.PrintAll();
    }

    else if (choice == 3) {

        string id;
        cout << "What course do you want to know about? ";
        cin >> id;
        cout << endl;

        // convert lower to uppercase
        for (char &c : id) c = toupper(c);

        tree.PrintCourse(id);
    }

    else if (choice == 9) {

        cout << "Thank you for using the course planner!" << endl;
    }

    else {
    	if (cin.fail()) {
    		cin.clear();
    	    string badInput;
    		cin >> badInput; // Displays the temp hold of char to display what user etered w/o crashing program

    		// Ensure input is not over 7 characters
    		if(badInput.length() > 7) {
    			badInput = badInput.substr(0,7); // prints our what user entered for ease of use
    		}
    		cout << badInput;
    		cin.ignore(1000, '\n'); // clears out leftover characters after string
    	}
    	else {
    		cout << choice; // Displays incorrect choice
    	}
    	cout << " is not a valid option." << endl;
    	}

}
}

