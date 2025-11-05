#ifndef USER_H
#define USER_H

#include <string>
#include <vector>

class User {
private:
    std::string name;
    int age;
    std::string gender;
    std::string phoneNumber;
    std::string profession;
    std::string school;
    double latitude;
    double longitude;
    bool premium;
    int minAgePreference;
    int maxAgePreference;
    int maxDistancePreference;
    std::string interestedGender;
    std::vector<std::string> likedUsers;
    std::string likedUsersStr;


public:
    // Constructor
    User(const std::string& name, int age, const std::string& gender, const std::string& phoneNumber,
         const std::string& profession, const std::string& school, double latitude, double longitude,
         bool premium, int minAgePref, int maxAgePref, int maxDistance, const std::string& interestedGender,
         const std::string& likedUsersStr);

    // Getter methods
    std::string getName() const;
    int getAge() const;
    std::string getGender() const;
    std::string getPhoneNumber() const;
    std::string getProfession() const;
    std::string getSchool() const;
    double getLatitude() const;
    double getLongitude() const;
    bool isPremium() const;
    int getMinAgePreference() const;
    int getMaxAgePreference() const;
    int getMaxDistancePreference() const;
    std::string getInterestedGender() const;
    std::vector<std::string> getLikedUsers() const;
    std::string getLikedUsersStr() const; 

    // Setter methods
    void setProfession(const std::string& profession);
    void setSchool(const std::string& school);

    // Method to add/remove liked users
    void addLikedUser(const std::string& phoneNumber);
    void removeLikedUser(const std::string& phoneNumber);
};

#endif // USER_H
