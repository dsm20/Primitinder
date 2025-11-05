#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <iomanip> // for std::quoted
#include "user.h"

// Include the User class definition here
// Node class for a doubly linked list
class Node {
public:
    User data;
    Node* next;
    Node* prev;

    Node(const User& user) : data(user), next(nullptr), prev(nullptr) {}
};

// UserList class representing a linked list of users
class UserList {
private:
    Node* head;

public:
    UserList() : head(nullptr) {}
    ~UserList() {
        while (head) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }

    // Add a user to the linked list
    void addUser(const User& user) {
        Node* newNode = new Node(user);
        if (!head) {
            head = newNode;
        } else {
            Node* temp = head;
            while (temp->next) {
                temp = temp->next;
            }
            temp->next = newNode;
            newNode->prev = temp;
        }
    }

    // Read user information from a JSON file and populate the linked list
    void readUsers(const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) {
            std::cerr << "Error opening file: " << filename << std::endl;
            return;
        }
        std::string line;
        while (std::getline(file, line)) {
            std::istringstream iss(line);
            std::string name, age, gender, phoneNumber, profession, school;
            double latitude, longitude;
            bool isPremium;
            int minAgePref, maxAgePref, maxDistance;
            std::string interestedGender, likedUsers;

            if (iss >> std::quoted(name) >> age >> gender >> std::quoted(phoneNumber) >> std::quoted(profession)
                >> std::quoted(school) >> latitude >> longitude >> std::boolalpha >> isPremium
                >> minAgePref >> maxAgePref >> maxDistance >> interestedGender >> std::quoted(likedUsers)) {
                // Create a User object with the extracted information
                User user(name, std::stoi(age), gender, phoneNumber, profession, school, latitude, longitude,
                          isPremium, minAgePref, maxAgePref, maxDistance, interestedGender, likedUsers);
                // Add the user to the linked list
                addUser(user);
            } else {
                std::cerr << "Error parsing line: " << line << std::endl;
            }
        }
        file.close();
    }
};


int getCount(Node* head) {
    if (head == nullptr) {
        return 0;
    }
    return 1 + getCount(head->next);
}

int main() {
    // Create a UserList object
    UserList userList;

    // Read user information from a JSON file
    userList.readUsers("users_medium1.txt");

    // Perform any further operations with the user data as needed
    std::cout << getCount(userList.head) << std::endl;

    return 0;
}
