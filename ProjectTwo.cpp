//============================================================================
// Name        : ProjectTwo.cpp
// Author      : Landon Dillon
// Description : CS 300 Project Two - ABCU Advising Assistance Program
//============================================================================

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

//============================================================================
// Course stores one line of data from the input file
//============================================================================
struct Course {
    string courseNumber;
    string title;
    vector<string> prerequisites;

    // Used by Search to signal that a course was not found
    bool isEmpty() const {
        return courseNumber.empty();
    }
};

//============================================================================
// BST node holds a course and pointers to child nodes
//============================================================================
struct Node {
    Course course;
    Node* left;
    Node* right;

    // Default constructor initializes empty child pointers
    Node() : left(nullptr), right(nullptr) {}

    // Course constructor ensures left and right are null before storing data
    Node(Course c) : Node() {
        course = c;
    }
};

/**
 * Recursively delete all nodes in a subtree to free memory
 */
void destroySubTree(Node* node) {
    if (node != nullptr) {
        destroySubTree(node->left);
        destroySubTree(node->right);
        delete node;
    }
}

//============================================================================
// Binary Search Tree stores courses sorted by courseNumber
//============================================================================
class BinarySearchTree {
private:
    Node* root;

    void addNode(Node* node, Course course);
    void inOrder(Node* node) const;

public:
    BinarySearchTree();
    ~BinarySearchTree();
    void Insert(Course course);
    Course Search(string courseNumber) const;
    void InOrder() const;
    void Clear();
};

/**
 * Default constructor creates an empty tree
 */
BinarySearchTree::BinarySearchTree() {
    root = nullptr;
}

/**
 * Destructor frees all nodes before the program ends
 */
BinarySearchTree::~BinarySearchTree() {
    Clear();
}

/**
 * Remove all courses so a new file can be loaded
 */
void BinarySearchTree::Clear() {
    destroySubTree(root);
    root = nullptr;
}

/**
 * Insert a course into the tree
 */
void BinarySearchTree::Insert(Course course) {
    if (root == nullptr) {
        root = new Node(course);
    }
    else {
        addNode(root, course);
    }
}

/**
 * Recursively find the correct location and insert the course
 */
void BinarySearchTree::addNode(Node* node, Course course) {
    // Smaller course numbers go left; larger or equal go right
    if (course.courseNumber < node->course.courseNumber) {
        if (node->left == nullptr) {
            node->left = new Node(course);
        }
        else {
            addNode(node->left, course);
        }
    }
    else {
        if (node->right == nullptr) {
            node->right = new Node(course);
        }
        else {
            addNode(node->right, course);
        }
    }
}

/**
 * Search for a course by course number
 * Comparison is case-insensitive to match sample program behavior
 */
Course BinarySearchTree::Search(string courseNumber) const {
    string searchKey = courseNumber;
    transform(searchKey.begin(), searchKey.end(), searchKey.begin(),
        [](unsigned char c) { return static_cast<char>(toupper(c)); });

    Node* current = root;
    while (current != nullptr) {
        string currentKey = current->course.courseNumber;
        transform(currentKey.begin(), currentKey.end(), currentKey.begin(),
            [](unsigned char c) { return static_cast<char>(toupper(c)); });

        if (searchKey == currentKey) {
            return current->course;
        }
        if (searchKey < currentKey) {
            current = current->left;
        }
        else {
            current = current->right;
        }
    }

    // Empty course means the course number was not found
    return Course();
}

/**
 * Public wrapper to begin in-order traversal at the root
 */
void BinarySearchTree::InOrder() const {
    inOrder(root);
}

/**
 * In-order traversal prints courses in alphanumeric order
 */
void BinarySearchTree::inOrder(Node* node) const {
    if (node == nullptr) {
        return;
    }

    inOrder(node->left);
    cout << node->course.courseNumber << ", " << node->course.title << endl;
    inOrder(node->right);
}

/**
 * Split a CSV line into tokens and ignore empty values from trailing commas
 */
vector<string> splitLine(const string& line) {
    vector<string> tokens;
    stringstream ss(line);
    string token;

    while (getline(ss, token, ',')) {
        if (!token.empty()) {
            tokens.push_back(token);
        }
    }

    return tokens;
}

/**
 * Check whether a prerequisite course number exists in the file
 */
bool courseNumberExists(const vector<string>& courseNumbers, const string& courseNumber) {
    for (const string& number : courseNumbers) {
        if (number == courseNumber) {
            return true;
        }
    }
    return false;
}

/**
 * Build a Course object from parsed CSV tokens
 */
Course buildCourseFromTokens(const vector<string>& tokens) {
    Course course;
    course.courseNumber = tokens.at(0);
    course.title = tokens.at(1);

    // Remaining tokens are prerequisite course numbers
    for (size_t i = 2; i < tokens.size(); i++) {
        course.prerequisites.push_back(tokens.at(i));
    }

    return course;
}

/**
 * Load courses from a CSV file into the binary search tree
 * Uses two passes: first to validate format, second to build objects
 */
bool loadCourses(const string& fileName, BinarySearchTree* courses) {
    ifstream file(fileName);
    if (!file.is_open()) {
        cout << "Unable to open file " << fileName << endl;
        return false;
    }

    vector<string> courseNumbers;
    string line;

    // Pass 1: each line must contain at least a course number and title
    while (getline(file, line)) {
        vector<string> tokens = splitLine(line);
        if (tokens.size() < 2) {
            cout << "Error: invalid file format." << endl;
            file.close();
            return false;
        }

        courseNumbers.push_back(tokens.at(0));
    }

    file.close();
    file.open(fileName);
    if (!file.is_open()) {
        cout << "Unable to reopen file " << fileName << endl;
        return false;
    }

    // Clear old data before loading a new file
    courses->Clear();

    // Pass 2: create course objects and verify prerequisites exist in the file
    while (getline(file, line)) {
        vector<string> tokens = splitLine(line);
        Course course = buildCourseFromTokens(tokens);

        for (const string& prerequisite : course.prerequisites) {
            if (!courseNumberExists(courseNumbers, prerequisite)) {
                cout << "Error: invalid prerequisite " << prerequisite << endl;
                file.close();
                courses->Clear();
                return false;
            }
        }

        courses->Insert(course);
    }

    file.close();
    return true;
}

/**
 * Display the menu options required by the project specification
 */
void displayMenu() {
    cout << "1. Load Data Structure." << endl;
    cout << "2. Print Course List." << endl;
    cout << "3. Print Course." << endl;
    cout << "9. Exit" << endl;
}

/**
 * Print all courses in alphanumeric order using BST in-order traversal
 */
void printCourseList(const BinarySearchTree* courses) {
    cout << "Here is a sample schedule:" << endl;
    courses->InOrder();
}

/**
 * Look up one course and print its title and prerequisites
 */
void printCourseInfo(const BinarySearchTree* courses, const string& courseNumber) {
    Course course = courses->Search(courseNumber);

    if (course.isEmpty()) {
        cout << "Course " << courseNumber << " not found." << endl;
        return;
    }

    cout << course.courseNumber << ", " << course.title << endl;

    if (course.prerequisites.empty()) {
        cout << "Prerequisites: None" << endl;
        return;
    }

    cout << "Prerequisites: ";
    for (size_t i = 0; i < course.prerequisites.size(); i++) {
        if (i > 0) {
            cout << ", ";
        }
        cout << course.prerequisites.at(i);
    }
    cout << endl;
}

/**
 * Main menu loop for the ABCU advising program
 */
int main() {
    BinarySearchTree* courses = new BinarySearchTree();
    bool dataLoaded = false;
    int choice = 0;

    cout << "Welcome to the course planner." << endl;

    while (choice != 9) {
        displayMenu();
        cout << "What would you like to do? ";

        // Recover if previous input left the stream in a failed state
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a menu number." << endl;
            continue;
        }

        switch (choice) {
        case 1: {
            string fileName;
            cout << "What file would you like to load? ";
            // Clear leftover newline after cin >> choice so getline reads the full filename
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            getline(cin, fileName);
            dataLoaded = loadCourses(fileName, courses);
            break;
        }

        case 2:
            // Option 2 requires file data to already be loaded
            if (!dataLoaded) {
                cout << "Please load data before printing the course list." << endl;
            }
            else {
                printCourseList(courses);
            }
            break;

        case 3:
            // Option 3 requires file data to already be loaded
            if (!dataLoaded) {
                cout << "Please load data before printing course information." << endl;
            }
            else {
                string courseNumber;
                cout << "What course do you want to know about? ";
                cin >> courseNumber;
                printCourseInfo(courses, courseNumber);
            }
            break;

        case 9:
            cout << "Thank you for using the course planner!" << endl;
            break;

        default:
            // Display an error when the user enters an invalid menu option
            cout << choice << " is not a valid option." << endl;
            break;
        }
    }

    delete courses;
    return 0;
}