#include "domain/Schedule.h"

#include <sstream>

#include "domain/Exceptions.h"

namespace css {

Schedule::Schedule(int weekday, int startPeriod, int endPeriod, int startWeek,
                   int endWeek)
    : weekday_(weekday),
      startPeriod_(startPeriod),
      endPeriod_(endPeriod),
      startWeek_(startWeek),
      endWeek_(endWeek) {
    if (weekday_ < 1 || weekday_ > 7) {
        throw DomainException("上课星期必须在 1-7 之间");
    }
    if (startPeriod_ < 1 || endPeriod_ > 14 || startPeriod_ > endPeriod_) {
        throw DomainException("上课节次不合法");
    }
    if (startWeek_ < 1 || endWeek_ > 30 || startWeek_ > endWeek_) {
        throw DomainException("上课周次不合法");
    }
}

bool Schedule::overlaps(const Schedule& other) const noexcept {
    if (weekday_ != other.weekday_) {
        return false;
    }
    const bool weeksOverlap =
        startWeek_ <= other.endWeek_ && other.startWeek_ <= endWeek_;
    const bool periodsOverlap =
        startPeriod_ <= other.endPeriod_ && other.startPeriod_ <= endPeriod_;
    return weeksOverlap && periodsOverlap;
}

std::string Schedule::toString() const {
    static const char* kWeekdayNames[] = {"", "周一", "周二", "周三", "周四",
                                          "周五", "周六", "周日"};
    std::ostringstream out;
    out << kWeekdayNames[weekday_] << " 第" << startPeriod_ << "-" << endPeriod_
        << "节 第" << startWeek_ << "-" << endWeek_ << "周";
    return out.str();
}

}  // namespace css
