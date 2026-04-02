#ifndef __PERSON__
#define __PERSON__

#include <stdio.h>

#include <map>
#include <string>
using namespace std;

class Person {
   private:
    map<string, const char*> data;

   public:
    Person(/* args */);
    const char* numberGet(string key);
    ~Person();
};

Person::Person(/* args */) {
    data["000"] = "18844742343";    // zdb
    data["001"] = "13337641583";    // zbq
    data["011"] = "18362892922";    //ycy
    data["111"] = "";
}

const char* Person::numberGet(string key) {
    map<string, const char*>::iterator tar = data.find(key);
    if (tar != data.end()) {
        return tar->second;
    } else {
        std::cout<<"NO NUMBER"<<std::endl;
        return NULL;
    }
}

Person::~Person() {}

#endif