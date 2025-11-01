//Name: Jayden Bergstrome
//Student# : A01434566

#include <iostream>
#include <vector>
#include <algorithm>
#include <iterator>
#include <fstream>
#include <string>
#include <sstream>
#include <stdio.h>
#include <stdlib.h>
#include "Course.hpp"

using namespace std;

/*
 * print schedule - outputs course schedule to the screen
 * @param courses Creates a vector for courses
 */
void printSchedule(const vector<Course>& courses)
{
    copy(courses.begin(), courses.end(), ostream_iterator<Course>(cout, "\n"));
}

// Used to keep original day char and accessible times
struct CourseEntry
{
    Course course;
    char dayChar;
    unsigned int start_time;
    unsigned int finish_time;
};

static bool timeOverlap(unsigned int aStart, unsigned int aEnd, unsigned int bStart, unsigned int bEnd) {
    return (aStart < bEnd) && (bStart < aEnd);
}

int main () {

    ifstream fin("../courses.txt");
    if (!fin)
    {
        cerr << "Error opening file" << endl;
        return 1;
    }

    vector<CourseEntry> entries;
    string title;
    char dayChar;
    unsigned int start_time;
    unsigned int finish_time;

    while (fin
        >> title
        >> dayChar
        >> start_time
        >> finish_time)
    {
        Course::dayOfWeek dayEnum = Course::MON; // default
        switch (dayChar)
        {
            case 'M': dayEnum = Course::MON; break;
            case 'T': dayEnum = Course::TUE; break;
            case 'W': dayEnum = Course::WED; break;
            case 'R': dayEnum = Course::THUR; break;
            case 'F': dayEnum = Course::FRI; break;
            default:
                cerr << "Invalid day of week" << endl;
                dayEnum = Course::MON;
                break;
        }

        Course c(title, dayEnum, start_time, finish_time);
        CourseEntry e { c, dayChar, start_time, finish_time };
        entries.push_back(e);
    }
    fin.close();

    sort(entries.begin(), entries.end(),
        [](const CourseEntry &a, const CourseEntry &b)
        {
            return a.course < b.course;
        });

    //TODO implement code to determine schedule conflicts

    vector<pair<Course, Course>> conflicts;
    for (size_t i = 0; i < entries.size(); i++)
    {
        for (size_t j = i + 1; j < entries.size(); j++)
        {
            if (entries[i].dayChar != entries[j].dayChar) continue;

            if (timeOverlap(entries[i].start_time,
                            entries[i].finish_time,
                            entries[j].start_time,
                            entries[j].finish_time))
            {
                conflicts.emplace_back(entries[i].course, entries[j].course);
            }
        }

    }


    if (!conflicts.empty()) {
        cout << "Schedule Conflicts Found:\n\n";
        for (const auto &p : conflicts) {
            cout << "CONFLICT:\n";
            cout << p.first << "\n";
            cout << p.second << "\n\n";
        }
    } else {
        cout << "No schedule conflicts found.\n\n";
    }


    vector<Course> sortedCourses;
    sortedCourses.reserve(entries.size());
    for (const auto &e : entries) sortedCourses.push_back(e.course);

    cout << "Complete Schedule (sorted):\n";
    printSchedule(sortedCourses);

    return 0;
}
