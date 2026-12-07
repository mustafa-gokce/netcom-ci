#ifndef NETCOM_MOCK_CLOCK_H
#define NETCOM_MOCK_CLOCK_H

#include <chrono>

#include "../core/include/Clock.h"

namespace netcom::MockClock {

class MockClock final : public Clock::Clock
{
public:
    /*
     * Clock of the tests that stands still until a test moves it, the steady time and the wall time move together.
     */
    explicit MockClock(const std::chrono::milliseconds time = std::chrono::milliseconds::zero(),
                       const std::chrono::milliseconds wallTime = std::chrono::milliseconds::zero())
        : Clock::Clock()
        , time(time)
        , wallTime(wallTime)
    {}
    ~MockClock() final = default;

    // delete copy constructor and copy assignment operator
    MockClock(const MockClock &) = delete;
    MockClock &operator=(const MockClock &) = delete;

    // delete move constructor and move assignment operator
    MockClock(MockClock &&) = delete;
    MockClock &operator=(MockClock &&) = delete;

public:
    /*
     * Get the steady time in milliseconds that the test set.
     */
    [[nodiscard]] std::chrono::milliseconds getTime() const final
    {
        // expose the steady time
        return this->time;
    }

    /*
     * Get the wall time in milliseconds since 1970 that the test set.
     */
    [[nodiscard]] std::chrono::milliseconds getWallTime() const final
    {
        // expose the wall time
        return this->wallTime;
    }

    /*
     * Set the steady time in milliseconds, the wall time stays.
     */
    void setTime(const std::chrono::milliseconds time)
    {
        // set the steady time
        this->time = time;
    }

    /*
     * Set the wall time in milliseconds since 1970, the steady time stays.
     */
    void setWallTime(const std::chrono::milliseconds wallTime)
    {
        // set the wall time
        this->wallTime = wallTime;
    }

    /*
     * Move the steady time and the wall time forward by a step in milliseconds.
     */
    void advanceTime(const std::chrono::milliseconds step)
    {
        // move both times
        this->time += step;
        this->wallTime += step;
    }

private:
    std::chrono::milliseconds time;     // steady time in milliseconds
    std::chrono::milliseconds wallTime; // wall time in milliseconds since 1970
};

} // namespace netcom::MockClock

#endif // NETCOM_MOCK_CLOCK_H
