// Course.h
#include <iostream>

using namespace std;
class Course {

public:
enum dayOfWeek {MON, TUE, WED, THUR, FRI};

Course (string title, dayOfWeek day, unsigned int start_time, unsigned int finish_time);
Course (const Course & m);

Course & operator = (Course m);
bool operator < (const Course & m) const;
bool operator == (const Course & m) const;

// Helper operator for output
friend ostream &operator << (ostream &os, const Course & m);

private:
    string title; // Name of Course
    dayOfWeek day; // Day of Course
    unsigned int start_time; // Course start time in HHMM format
    unsigned int finish_time; // Course finish time in HHMM format

};
