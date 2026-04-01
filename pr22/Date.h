#ifndef DATE_H
#define DATE_H

#include <ctime>
#include <string>
#include <sstream>
#include <iomanip>

class Date {
private:
    int year;
    int month;
    int day;

public:
    Date();
    Date(int y, int m, int d);

    int getYear() const { return year; }
    int getMonth() const { return month; }
    int getDay() const { return day; }

    std::string toString() const;

    bool operator<(const Date& other) const;
    bool operator>(const Date& other) const;
    bool operator<=(const Date& other) const;
    bool operator>=(const Date& other) const;
    bool operator==(const Date& other) const;

    static Date now();
};

#endif