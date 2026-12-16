/*
 * ProjectTwo.cpp
 *
 *  Created on: Dec 14, 2026
 *      Author: Mindy Conkrite
 */

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>
#include <unordered_set>

using namespace std;

struct Course {
	string courseNumber;
	string title;
	vector<string> prerequisites;
};
struct Node{
	Course course;
	Node* left;
	Node* right;

	Node(Course newCourse){
		course = newCourse;
		left = nullptr;
		right = nullptr;
	}
};
// Inserts a new course into the binary search tree.
Node* insertCourse(Node* node, Course course){
	if (node == nullptr){
		return new Node(course);
	}

if (course.courseNumber < node->course.courseNumber){
	node->left = insertCourse(node->left, course);
}
else if (course.courseNumber > node->course.courseNumber){
	node->right = insertCourse(node->right,course);
}
return node;
}
// Searches the tree for a specific course.
Node* searchCourse(Node* node, string courseNumber){
	if (node == nullptr){
		return nullptr;
	}
	if (courseNumber == node->course.courseNumber){
		return node;
	}
	if (courseNumber < node->course.courseNumber){
		return searchCourse(node->left, courseNumber);
	}
	return searchCourse(node->right,courseNumber);

}
// Prints all courses in alphanumeric order.
void printCourseList(Node*node){
	if (node == nullptr){
		return;
	}
	printCourseList(node->left);

	cout << node->course.courseNumber << ","
			<<node->course.title << endl;

			printCourseList(node->right);

	}
// Frees the memory used by the binary search tree
void deleteTree(Node*node){
	if (node == nullptr){
		return;
	}
	deleteTree(node->left);
	deleteTree(node->right);

	delete node;
}
//Removes extra spaces from the course data.
string trim(string text){
	size_t start = text.find_first_not_of(" \t\r\n");

	if (start == string::npos){
		return"";
	}
	size_t end = text.find_last_not_of(" \t\r\n");

	return text.substr(start, end - start +1);
}
//Converts course numbers to uppercase
string toUpperCase(string text){
	for (char& c : text){
		c = toupper(static_cast<unsigned char>(c));
	}
	return text;

}
// Reads and validates course data before loading the tree.

bool loadCourses(string fileName, Node*& root) {

    ifstream file(fileName);



    if (!file.is_open()) {

        cout << "Error: Unable to open file." << endl;

        return false;

    }



    vector<Course> courses;

    unordered_set<string> courseNumbers;

    string line;



    // Read each line of the CSV file.

    while (getline(file, line)) {

        if (trim(line).empty()) {

            continue;

        }



        stringstream ss(line);

        Course course;

        string prerequisite;



        getline(ss, course.courseNumber, ',');

        getline(ss, course.title, ',');



        course.courseNumber = toUpperCase(trim(course.courseNumber));

        course.title = trim(course.title);



        if (course.courseNumber.empty() || course.title.empty()) {

            cout << "Error: Invalid course data." << endl;

            return false;

        }



        // Store any prerequisites listed for the course.

        while (getline(ss, prerequisite, ',')) {

            prerequisite = toUpperCase(trim(prerequisite));



            if (!prerequisite.empty()) {

                course.prerequisites.push_back(prerequisite);

            }

        }



        if (!courseNumbers.insert(course.courseNumber).second) {

            cout << "Error: Duplicate course number." << endl;

            return false;

        }



        courses.push_back(course);

    }



    // Validate prerequisites after reading all courses.

    for (const Course& course : courses) {

        for (const string& prerequisite : course.prerequisites) {

            if (courseNumbers.count(prerequisite) == 0) {

                cout << "Error: Missing prerequisite "

                     << prerequisite << endl;

                return false;

            }

        }

    }



    if (courses.empty() || file.bad()) {

        cout << "Error: Unable to read course data." << endl;

        return false;

    }



    // Replace the old tree with the validated course data.

    deleteTree(root);

    root = nullptr;



    for (const Course& course : courses) {

        root = insertCourse(root, course);

    }



    cout << "Courses loaded successfully." << endl;

    return true;

}
// Displays a course and its prerequisites.

void printCourseInfo(Node* root, string courseNumber) {

    courseNumber = toUpperCase(trim(courseNumber));



    Node* found = searchCourse(root, courseNumber);



    if (found == nullptr) {

        cout << "Course not found." << endl;

        return;

    }



    cout << found->course.courseNumber << ", "

         << found->course.title << endl;



    cout << "Prerequisites:" << endl;



    if (found->course.prerequisites.empty()) {

        cout << "None" << endl;

    }

    else {

        for (const string& prerequisite : found->course.prerequisites) {

            Node* required = searchCourse(root, prerequisite);



            if (required != nullptr) {

                cout << required->course.courseNumber << ", "

                     << required->course.title << endl;

            }

        }

    }

}
int main() {

    Node* root = nullptr;

    string choice;

    string fileName;

    string courseNumber;



    cout << "Welcome to the course planner." << endl;



    // Displays the menu until the user chooses to exit.

    while (choice != "9") {

        cout << "\n1. Load Data Structure." << endl;

        cout << "2. Print Course List." << endl;

        cout << "3. Print Course." << endl;

        cout << "9. Exit." << endl;



        cout << "\nWhat would you like to do? ";

        if (!getline(cin, choice)) {

            break;

        }

        choice = trim(choice);



        if (choice == "1") {

            cout << "Enter the course file name: ";

            if (!getline(cin, fileName)) {

                break;

            }

            loadCourses(trim(fileName), root);

        }

        else if (choice == "2") {

            if (root == nullptr) {

                cout << "Please load the course data first." << endl;

            }

            else {

                cout << "Here is the course list:" << endl;

                printCourseList(root);

            }

        }

        else if (choice == "3") {

            if (root == nullptr) {

                cout << "Please load the course data first." << endl;

            }

            else {

                cout << "What course do you want to know about? ";

                if (!getline(cin, courseNumber)) {

                    break;

                }

                printCourseInfo(root, courseNumber);

            }

        }

        else if (choice != "9") {

            cout << choice << " is not a valid option." << endl;

        }

    }



    // Releases the memory before exiting.

    deleteTree(root);



    cout << "Thank you for using the course planner!" << endl;



    return 0;

}



