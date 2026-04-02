#ifndef __USER__
#define __USER__

//#include "../net/httplib.h"

class User {
   private:
    int userID;
    bool linkStatus;

   public:
    User(int _userID);
    User();
    bool link();
    void setlink(bool link){linkStatus = link;}
    bool getLinkStatus();
    void setLinkStatus(bool newStatus);
    int getID() { return userID; }
    ~User();
};

User::User(/* args */) {
    userID = 0;
    linkStatus = false;
}
User::User(int _userID) {
    userID = 0;
    linkStatus = false;
}
bool User::getLinkStatus() { return linkStatus; }
void User::setLinkStatus(bool newStatus) { linkStatus = newStatus; }
User::~User() {}

#endif