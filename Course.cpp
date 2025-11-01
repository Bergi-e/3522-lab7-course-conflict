#include "Course.hpp"
#include <utility>

using namespace std;

Course::Course (string title, dayOfWeek day, unsigned int start_time, unsigned int finish_time) : title (title), day (day), start_time (start_time), finish_time (finish_time)
{
}
Course::Course (const Course & m) : title (m.title), day (m.day), start_time (m.start_time), finish_time (m.finish_time)
{
}

Course & Course::operator =(Course m) {
    swap(title, m.title);
    swap(day, m.day);
    swap(start_time, m.start_time);
    swap(finish_time, m.finish_time);
    return *this;
}
bool Course::operator == (const Course & m) const {
    return title == m.title
        && day == m.day
        && start_time == m.start_time
        && finish_time == m.finish_time;
}

bool Course::operator < (const Course & m) const
{
    // Sorts by day (Monday-Friday)
    if (day != m.day) return day < m.day;
    // Then by start time
    if (start_time != m.start_time) return start_time < m.start_time;
    // Then by finish time
    if (finish_time != m.finish_time) return finish_time < m.finish_time;
    // Then by title
    return title < m.title;
}

ostream & operator << (ostream &os, const Course & m)
{
    char d = ' ';
    switch (m.day)
        {
        case Course::MON: d = 'M'; break;
        case Course::TUE: d = 'T'; break;
        case Course::WED: d = 'W'; break;
        case Course::THUR: d = 'R'; break;
        case Course::FRI: d = 'F'; break;
        default: d = '_'; break;
    }

    os << m.title
    << " "
    << d
    << " "
    << m.start_time
    << " "
    << m.finish_time;
    return os;
}