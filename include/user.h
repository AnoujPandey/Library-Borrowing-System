
#ifndef USER_H
#define USER_H

#include <string>

class Library;
class User // Abstract parent class
{
protected:
    int userId;
    std::string name;

private:
    std::string username;
    std::string password;

public:
    User(int id, const std::string &n,
         const std::string &user,
         const std::string &pass);

    int getUserId() const;
    std::string getName() const;
    std::string getUsername() const;

    bool checkPassword(const std::string &enteredPassword) const;

    virtual void showMenu(Library &lib) = 0;

    virtual std::string toFileString() const = 0;

    virtual ~User();
};
#endif
Add abstract User class declaration