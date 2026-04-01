#include "Date.h"
#include <ctime>
#include <sstream>
#include <iomanip>

#ifdef _WIN32
#define _CRT_SECURE_NO_WARNINGS
#endif

Date::Date() : year(1970), month(1), day(1) {}

Date::Date(int y, int m, int d) : year(y), month(m), day(d) {}

std::string Date::toString() const {
    std::ostringstream oss;
    oss << std::setfill('0') << std::setw(4) << year << "-"
        << std::setw(2) << month << "-"
        << std::setw(2) << day;
    return oss.str();
}

bool Date::operator<(const Date& other) const {
    if (year != other.year) return year < other.year;
    if (month != other.month) return month < other.month;
    return day < other.day;
}

bool Date::operator>(const Date& other) const {
    return other < *this;
}

bool Date::operator<=(const Date& other) const {
    return !(*this > other);
}

bool Date::operator>=(const Date& other) const {
    return !(*this < other);
}

bool Date::operator==(const Date& other) const {
    return year == other.year && month == other.month && day == other.day;
}

Date Date::now() {
    time_t t = time(nullptr);
    tm now;

#ifdef _WIN32
    localtime_s(&now, &t);
#else
    now = *localtime(&t);
#endif

    return Date(now.tm_year + 1900, now.tm_mon + 1, now.tm_mday);
}