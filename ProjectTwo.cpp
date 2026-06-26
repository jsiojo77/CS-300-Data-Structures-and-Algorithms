[ProjectTwo.cpp](https://github.com/user-attachments/files/29388504/ProjectTwo.cpp)
//============================================================================
// Name        : ProjectTwo.cpp
// Author      : Seven Siojo
// Version     : 1.0
// Description : ABCU advising assistance program for CS 300 Project Two
//============================================================================

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <set>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

struct Course {
    string courseNumber;
    string title;
    vector<string> prerequisites;
};

string trim(const string& value) {
    size_t start = 0;
    while (start < value.length() && isspace(static_cast<unsigned char>(value[start]))) {
        ++start;
    }

    size_t end = value.length();
    while (end > start && isspace(static_cast<unsigned char>(value[end - 1]))) {
        --end;
    }

    return value.substr(start, end - start);
}

string toUpperCase(string value) {
    transform(value.begin(), value.end(), value.begin(), [](unsigned char ch) {
        return static_cast<char>(toupper(ch));
    });
    return value;
}

vector<string> splitCsvLine(const string& line) {
    vector<string> tokens;
    string token;
    stringstream lineStream(line);

    while (getline(lineStream, token, ',')) {
        tokens.push_back(trim(token));
    }

    return tokens;
}

class BinarySearchTree {
private:
    struct Node {
        Course course;
        Node* left;
        Node* right;

        explicit Node(Course aCourse) {
            course = aCourse;
            left = nullptr;
            right = nullptr;
        }
    };

    Node* root;
    unsigned int courseCount;

    void clear(Node* node) {
        if (node != nullptr) {
            clear(node->left);
            clear(node->right);
            delete node;
        }
    }

    bool insert(Node*& node, Course course) {
        if (node == nullptr) {
            node = new Node(course);
            ++courseCount;
            return true;
        }

        if (course.courseNumber == node->course.courseNumber) {
            return false;
        }

        if (course.courseNumber < node->course.courseNumber) {
            return insert(node->left, course);
        }

        return insert(node->right, course);
    }

    void inOrder(Node* node) const {
        if (node != nullptr) {
            inOrder(node->left);
            cout << node->course.courseNumber << ", " << node->course.title << endl;
            inOrder(node->right);
        }
    }

    Course* search(Node* node, const string& courseNumber) const {
        if (node == nullptr) {
            return nullptr;
        }

        if (courseNumber == node->course.courseNumber) {
            return &node->course;
        }

        if (courseNumber < node->course.courseNumber) {
            return search(node->left, courseNumber);
        }

        return search(node->right, courseNumber);
    }

public:
    BinarySearchTree() {
        root = nullptr;
        courseCount = 0;
    }

    ~BinarySearchTree() {
        clear();
    }

    void clear() {
        clear(root);
        root = nullptr;
        courseCount = 0;
    }

    bool insert(Course course) {
        return insert(root, course);
    }

    Course* search(const string& courseNumber) const {
        return search(root, toUpperCase(trim(courseNumber)));
    }

    void printCourseList() const {
        inOrder(root);
    }

    bool empty() const {
        return courseCount == 0;
    }

    unsigned int size() const {
        return courseCount;
    }
};

bool loadCourses(const string& fileName, BinarySearchTree& courses) {
    ifstream inputFile(fileName);

    if (!inputFile.is_open()) {
        cout << "Error: Could not open file " << fileName << endl;
        return false;
    }

    vector<Course> parsedCourses;
    set<string> courseNumbers;
    string line;
    unsigned int lineNumber = 0;

    while (getline(inputFile, line)) {
        ++lineNumber;

        if (trim(line).empty()) {
            continue;
        }

        vector<string> tokens = splitCsvLine(line);

        if (tokens.size() < 2 || tokens[0].empty() || tokens[1].empty()) {
            cout << "Error: Line " << lineNumber
                 << " must include at least a course number and course title." << endl;
            return false;
        }

        Course course;
        course.courseNumber = toUpperCase(tokens[0]);
        course.title = tokens[1];

        if (courseNumbers.count(course.courseNumber) > 0) {
            cout << "Error: Duplicate course number found: " << course.courseNumber << endl;
            return false;
        }

        courseNumbers.insert(course.courseNumber);

        for (size_t i = 2; i < tokens.size(); ++i) {
            if (!tokens[i].empty()) {
                course.prerequisites.push_back(toUpperCase(tokens[i]));
            }
        }

        parsedCourses.push_back(course);
    }

    for (const Course& course : parsedCourses) {
        for (const string& prerequisite : course.prerequisites) {
            if (courseNumbers.count(prerequisite) == 0) {
                cout << "Error: Prerequisite " << prerequisite << " for "
                     << course.courseNumber << " is not listed as a course in the file." << endl;
                return false;
            }
        }
    }

    courses.clear();

    for (const Course& course : parsedCourses) {
        courses.insert(course);
    }

    cout << courses.size() << " courses loaded successfully." << endl;
    return true;
}

void printCourseInformation(const BinarySearchTree& courses, const string& courseNumber) {
    Course* course = courses.search(courseNumber);

    if (course == nullptr) {
        cout << "Course " << toUpperCase(trim(courseNumber)) << " was not found." << endl;
        return;
    }

    cout << course->courseNumber << ", " << course->title << endl;

    if (course->prerequisites.empty()) {
        cout << "Prerequisites: None" << endl;
        return;
    }

    cout << "Prerequisites: ";

    for (size_t i = 0; i < course->prerequisites.size(); ++i) {
        Course* prerequisite = courses.search(course->prerequisites[i]);

        if (i > 0) {
            cout << "; ";
        }

        if (prerequisite != nullptr) {
            cout << prerequisite->courseNumber << ", " << prerequisite->title;
        } else {
            cout << course->prerequisites[i] << " (title unavailable)";
        }
    }

    cout << endl;
}

void printMenu() {
    cout << endl;
    cout << "1. Load Data Structure." << endl;
    cout << "2. Print Course List." << endl;
    cout << "3. Print Course." << endl;
    cout << "9. Exit" << endl;
    cout << "What would you like to do? ";
}

int getMenuChoice() {
    string input;
    getline(cin, input);

    try {
        size_t processedCharacters = 0;
        int choice = stoi(trim(input), &processedCharacters);

        if (processedCharacters != trim(input).length()) {
            return -1;
        }

        return choice;
    } catch (...) {
        return -1;
    }
}

int main() {
    BinarySearchTree courses;
    int choice = 0;

    cout << "Welcome to the course planner." << endl;

    while (choice != 9) {
        printMenu();
        choice = getMenuChoice();

        switch (choice) {
        case 1: {
            string fileName;
            cout << "Enter the course data file name: ";
            getline(cin, fileName);
            loadCourses(trim(fileName), courses);
            break;
        }
        case 2:
            if (courses.empty()) {
                cout << "Please load the course data before printing the course list." << endl;
            } else {
                cout << "Here is a sample schedule:" << endl;
                courses.printCourseList();
            }
            break;
        case 3: {
            if (courses.empty()) {
                cout << "Please load the course data before searching for a course." << endl;
                break;
            }

            string courseNumber;
            cout << "What course do you want to know about? ";
            getline(cin, courseNumber);
            printCourseInformation(courses, courseNumber);
            break;
        }
        case 9:
            cout << "Thank you for using the course planner!" << endl;
            break;
        default:
            cout << choice << " is not a valid option." << endl;
            break;
        }
    }

    return 0;
}
