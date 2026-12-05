#pragma once

#include <string>

namespace css {

/// 上课时间值对象：星期、节次区间、周次区间。
class Schedule {
public:
    Schedule(int weekday, int startPeriod, int endPeriod, int startWeek,
             int endWeek);

    int weekday() const noexcept { return weekday_; }
    int startPeriod() const noexcept { return startPeriod_; }
    int endPeriod() const noexcept { return endPeriod_; }
    int startWeek() const noexcept { return startWeek_; }
    int endWeek() const noexcept { return endWeek_; }

    /// 判断两个上课时间在星期、周次和节次上是否存在重叠。
    bool overlaps(const Schedule& other) const noexcept;

    /// 返回便于终端展示的时间描述，例如“周一 第1-2节 第1-16周”。
    std::string toString() const;

private:
    int weekday_;
    int startPeriod_;
    int endPeriod_;
    int startWeek_;
    int endWeek_;
};

}  // namespace css
