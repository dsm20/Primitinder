    #include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <iomanip> // for std::quoted
#include "user.h"
#include <cmath> 
// Node class for a singly linked list
class Node {
public:
    User data;
    Node* next;

    Node(const User& user) : data(user), next(nullptr) {}
};

// UserList class representing a linked list of users
class UserList {
private:

public:
    Node* head;
    UserList() : head(nullptr) {}
    ~UserList() {
        while (head) {
            Node* temp = head;
            head = head->next;
            delete temp;
            temp = nullptr; // Set the deleted pointer to nullptr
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

        // Read each line from the file and add users to the linked list using addUser
        while (std::getline(file, line)) {
            std::istringstream iss(line);
            std::string name, age, gender, phoneNumber, profession, school;
            double latitude, longitude;
            bool isPremium;
            int minAgePref, maxAgePref, maxDistance;
            std::string interestedGender, likedUsers;

            if (iss >> name >> age >> gender >> phoneNumber >> profession
                >> school >> latitude >> longitude >> std::boolalpha >> isPremium
                >> minAgePref >> maxAgePref >> maxDistance >> interestedGender >> likedUsers) {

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

    // Get the number of users in the linked list
    int getCount() {
        Node* temp = head;
        int count = 0;
        while (temp) {
            count++;
            temp = temp->next;
        }
        return count;
    }
};

// Misc. methods

// Return a User object given a phone number
User returnUser(std::string phone, Node*  userListHead)
{
    Node* temp = userListHead;
    //std::cout << "defined temp" << std::endl;
    while (temp) {
        // Access the user data with temp->data
        //std::cout << "Phone number: " << phone << " Number inside userList: " << temp->data.getPhoneNumber() << std::endl;
        if (temp->data.getPhoneNumber() == phone)
        {
            return temp->data; // Assuming the User class has a copy constructor
        }
        // Move to the next node
        if (temp->next == nullptr)
        {
            break;
        }
        //std::cout << "Not the right number" << std::endl;
        temp = temp->next;
    }
    // Return a default User object if the user is not found
    return User("", 0, "", "", "", "", 0.0, 0.0, false, 0, 0, 0, "", "");
}

// calculate the distance between two coordinates using Haversine formula
double calculateDistance(double lat1, double lon1, double lat2, double lon2) {
    const double radiusOfEarth = 6371.0; // Earth's radius in kilometers

    // convert latitude and longitude from degrees to radians
    lat1 *= M_PI / 180.0;
    lon1 *= M_PI / 180.0;
    lat2 *= M_PI / 180.0;
    lon2 *= M_PI / 180.0;

    // Haversine formula
    double dLat = lat2 - lat1;
    double dLon = lon2 - lon1;
    double a = sin(dLat / 2.0) * sin(dLat / 2.0) + cos(lat1) * cos(lat2) * sin(dLon / 2.0) * sin(dLon / 2.0);
    double c = 2.0 * atan2(sqrt(a), sqrt(1.0 - a));
    // distance in kilometers
    double distanceKM = radiusOfEarth * c;
    // convert it to distance in miles
    double distanceMiles = distanceKM * 0.621371;

    return distanceMiles;
}


// Method to check if a user qualifies for another user's preferences of age, gender, and distance
bool userQualifies(const User& user, const User& otherUser) {
    // Check if the user's age is within the other user's age preference
    if (otherUser.getAge() < user.getMinAgePreference() || otherUser.getAge() > user.getMaxAgePreference()) {
        return false;
    }
    // Check if the other user's age is within the user's age preference
    if (otherUser.getAge() < user.getMinAgePreference() || otherUser.getAge() > user.getMaxAgePreference()) {
        return false;
    }
    // Check if the otherUser is too far from the user using Haversine formula
    double distance = calculateDistance(user.getLatitude(), user.getLongitude(), otherUser.getLatitude(), otherUser.getLongitude());
    if (distance > user.getMaxDistancePreference()) {
        return false;
    }
    // Check gender
    if (user.getInterestedGender() != "Both" && user.getInterestedGender() != otherUser.getGender()) {
        return false;
    }

    if (user.getPhoneNumber() == otherUser.getPhoneNumber())
    {
        return false;
    }   
    return true;
}

// Method to print a user's information
std::string printUser(User user)
{
    if (user.getProfession() != "Undisclosed")
    {
        if (user.getSchool() != "Undisclosed")
        {
           std::string tempProfession = user.getProfession();
           std::string tempSchool = user.getSchool();
           std::replace(tempProfession.begin(), tempProfession.end(), '_', ' '); 
           std::replace(tempSchool.begin(), tempSchool.end(), '_', ' ');
           return user.getName() + " " + std::to_string(user.getAge()) + "\n" + tempProfession + "\n" + tempSchool;
        }
        else
        {
            std::string tempProfession = user.getProfession();
            std::replace(tempProfession.begin(), tempProfession.end(), '_', ' ');
            return user.getName() + " " + std::to_string(user.getAge()) + "\n" + tempProfession;
        }
    }
    else
    { 
        if (user.getSchool() != "Undisclosed")
        {
            std::string tempSchool = user.getSchool();
            std::replace(tempSchool.begin(), tempSchool.end(), '_', ' ');
            return user.getName() + " " + std::to_string(user.getAge()) + "\n" + tempSchool;
        }
        else
        {
            return user.getName() + " " + std::to_string(user.getAge());
        }
    }
}

// Method to get a list of users who liked the current user
std::vector<User> getUsersWhoLikedMe(User user, Node* userListHead)
{
    std::vector<User> usersWhoLikedMe;
    Node* temp = userListHead;
    while (temp) {
        // Access the user data with temp->data
        for (int i = 0; i < temp->data.getLikedUsers().size(); i++)
        {
            if (temp->data.getLikedUsers()[i] == user.getPhoneNumber())
            {
                usersWhoLikedMe.push_back(temp->data);
                if (temp->next == nullptr)
                {
                    break;
                }
            }
        }
        // Move to the next node
        temp = temp->next;
    }
    return usersWhoLikedMe;
}

// Method to sort matches by phone number
bool sortMatches(User user1, User user2)
{
    return user1.getPhoneNumber() < user2.getPhoneNumber();
}

// Method to get a list of users who liked the current user
std::vector<User> getMatches(User user, Node* userListHead)
{
    std::vector<User> matchList;
    Node* temp = userListHead;
    while (temp) {
        // Access the user data with temp->data
        for (int i = 0; i < temp->data.getLikedUsers().size(); i++)
        {
            if (temp->data.getLikedUsers()[i] == user.getPhoneNumber())
            {
                for (int j = 0; j < user.getLikedUsers().size(); j++)
                {
                    if (user.getLikedUsers()[j] == temp->data.getPhoneNumber())
                    {
                        matchList.push_back(temp->data);
                    }
                }   
            }
        }
        // Move to the next node
        temp = temp->next;
    }
    //std::cout << "about to return matchList" << std::endl;
    return matchList;
}

// Usage
// ./a.out users_medium1.txt output.txt phoneNumber profile/match/like/unmatch phoneNumberOther/block phoneNumberOther
int main(int argc, char* argv[]) {
    std::string usersFileName = argv[1];
    std::string outputFileName = argv[2];
    std::string phoneNumber = argv[3];
    std::string cmd = argv[4];
    if (cmd == "block" || cmd == "unmatch") {
        std::string phoneNumberOther = argv[5];
    }

    // Create a UserList object
    UserList userList;

    // Initialize the user being inputted
    User inputUser = User("", 0, "", "", "", "", 0.0, 0.0, false, 0, 0, 0, "", "");

    // Read user information from a JSON file
    userList.readUsers(usersFileName);

    // Open output file
    std::ofstream output(outputFileName);

    // Create User object to draw information from
    Node* temp = userList.head;
    while (temp) {
        // Access the user data with temp->data
        if (temp->data.getPhoneNumber() == phoneNumber)
        {
            inputUser = temp->data; // Assuming the User class has a copy constructor
        }
        // Move to the next node
        temp = temp->next;
    }
    // Create match list for current user 
    std::vector<User> matchList = getMatches(inputUser, userList.head);

    // profile command
    if (cmd == "profile")

    {
        temp = userList.head;
        bool usersExist = false;
        bool userExist = false; 
        std::vector<User> validUsers;
        while (temp) {
            // Access the user data with temp->data
            User tempUser = temp->data; // Assuming the User class has a copy constructor
            if (userQualifies(inputUser, tempUser))
            {
                validUsers.push_back(tempUser);
            }
            // Move to the next node
            temp = temp->next;
        }

        // No users
        if (validUsers.size() == 0)
        {
            output << "There are no users matching with your preference at this moment." << std::endl;
        }
        else
        {
            for (int i = 0; i < validUsers.size()-1; i++)
            {
                output << printUser(validUsers[i]) << std::endl;
                output << "" << std::endl;
            }
            output << printUser(validUsers[validUsers.size()-1]) << std::endl;
        }
    }

    // match command
    if (cmd == "match")
    {
        std::sort(matchList.begin(), matchList.end(), sortMatches);
        // If no matches are found
        if (matchList.size() == 0)
        {
            output << "You do not have any matches at this moment." << std::endl;
        }
        // Print the match list
        for (int i = 0; i < matchList.size()-1; i++)
        {
            output << printUser(matchList[i]) << std::endl;
            output << "" << std::endl;
        }
        output << printUser(matchList[matchList.size()-1]) << std::endl;
    }

    // like command
    if (cmd == "like")
    {
        if (inputUser.isPremium())
        {
            std::vector<User> usersWhoLikedMe = getUsersWhoLikedMe(inputUser, userList.head);
            if (usersWhoLikedMe.size() == 0)
            {
                output << "You have not received any likes so far." << std::endl;
            }
            for (int i = 0; i < usersWhoLikedMe.size()-1; i++)
            {
                output << printUser(usersWhoLikedMe[i]) << std::endl;
                output << "" << std::endl; 
            }
            output << printUser(usersWhoLikedMe[usersWhoLikedMe.size()-1]) << std::endl;
        }
        else
        {
            output << "Only premium users can view who liked you." << std::endl;
        }

    }

    // unmatch command
    if (cmd == "unmatch")
    {
        std::sort(matchList.begin(), matchList.end(), sortMatches);
        std::string phoneNumberOther = argv[5];
        output << inputUser.getName() << "'s match list:" << std::endl;
        output << "" << std::endl;

        // If no matches are found
        if (matchList.size() < 2)
        {
            output << "You do not have any matches at this moment." << std::endl;
            output << "" << std::endl;
        }

        // Print the match list excluding the unmatched user
        for (int i = 0; i < matchList.size()-1; i++)
        {
            if (matchList[i].getPhoneNumber() != phoneNumberOther)
            {
            output << printUser(matchList[i]) << std::endl;
            output << "" << std::endl;
            }
        }
            if (matchList[matchList.size()-1].getPhoneNumber() != phoneNumberOther)
            {
            output << printUser(matchList[matchList.size()-1]) << std::endl;
            output << "" << std::endl;
            }

        // Beauty prints  
        output << "======" << std::endl;
        output << "" << std::endl;

        // Print the unmatched user's match list excluding the current user
        User otherUser = returnUser(phoneNumberOther, userList.head);
        std::vector<User> matchListOther = getMatches(otherUser, userList.head);
        std::sort(matchListOther.begin(), matchListOther.end(), sortMatches);

        // Beauty prints
        output << returnUser(phoneNumberOther, userList.head).getName() << "'s match list:" << std::endl;
        output << "" << std::endl;

        // If no matches are found
        if (matchListOther.size() < 2)
        {
            output << "You do not have any matches at this moment." << std::endl;
        }

        for (int i = 0; i < matchListOther.size()-1; i++)
        {
            if (matchListOther[i].getPhoneNumber() != phoneNumber)
            {
            output << printUser(matchListOther[i]) << std::endl;
            if (matchListOther.size() != 2 && i != matchListOther.size()-2)
            {
                output << "" << std::endl;
            }

            }
        }
        if (matchListOther[matchListOther.size()-1].getPhoneNumber() != phoneNumber)
        {
            output << printUser(matchListOther[matchListOther.size()-1]) << std::endl; 
        }
        
    }

    // block command
    if (cmd == "block")
    {

        temp = userList.head;
        std::vector<User> validUsers;
        std::vector<User> validUsersOther;
        User otherUser = returnUser(argv[5], userList.head);
        while (temp) {
            // Access the user data with temp->data
            User tempUser = temp->data; // Assuming the User class has a copy constructor
            if (userQualifies(inputUser, tempUser))
            {
                validUsers.push_back(tempUser);
            }
            if (userQualifies(otherUser, tempUser))
            {
                validUsersOther.push_back(tempUser);
            }
            // Move to the next node
            temp = temp->next;
        }

        // Print header
        output << "profiles shown to " << inputUser.getName() << ":" << std::endl;
        output << "" << std::endl;

        // No users
        if (validUsers.size() == 0)
        {
            output << "There are no users matching with your preference at this moment." << std::endl;
        }
        else
        {
            for (int i = 0; i < validUsers.size()-1; i++)
            {
                if (validUsers[i].getPhoneNumber() != argv[5])
                {
                output << printUser(validUsers[i]) << std::endl;
                output << "" << std::endl;         
                }           
            }
            output << printUser(validUsers[validUsers.size()-1]) << std::endl;
        }
        // Beauty prints  
        output << "" << std::endl;
        output << "======" << std::endl;
        output << "" << std::endl;

        // Print header
        output << "profiles shown to " << otherUser.getName() << ":" << std::endl;
        output << "" << std::endl;

        // No users
        if (validUsersOther.size() == 0)
        {
            output << "There are no users matching with your preference at this moment." << std::endl;
        }
        else
        {
            for (int i = 0; i < validUsersOther.size()-1; i++)
            {
                if (validUsersOther[i].getPhoneNumber() != inputUser.getPhoneNumber())
                {
                output << printUser(validUsersOther[i]) << std::endl;
                if ((validUsersOther[i+1].getPhoneNumber() != inputUser.getPhoneNumber()) && (i != validUsersOther.size()-2))
                {
                    output << "" << std::endl;     
                }    
                }           
            }
            if (validUsersOther[validUsersOther.size()-1].getPhoneNumber() != inputUser.getPhoneNumber())
            {
                output << printUser(validUsersOther[validUsersOther.size()-1]) << std::endl;
            }
        }
    }
    
    // Close files
    output.close();
    
    // Deconstruct userList
    userList.~UserList();

    return 0;
}

