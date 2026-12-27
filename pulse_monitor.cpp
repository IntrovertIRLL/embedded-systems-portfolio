// Standalone synthetic-input demonstration; no university project code.
#include <cassert>
#include <cstdint>
#include <iostream>

class PulseMonitor {
public:
    enum class Result { ignored, started, valid, too_short, too_long };

    PulseMonitor(std::uint32_t minimum_us, std::uint32_t maximum_us)
        : minimum_(minimum_us), maximum_(maximum_us) {
        assert(minimum_ > 0 && minimum_ <= maximum_);
    }

    // Edges supplied as active-low digital signals. Time is a 32-bit
    // microsecond clock; consecutive edges must be less than one wrap apart.
    Result edge(bool high, std::uint32_t now_us) {
        if (!high) {
            if (active_) return Result::ignored;
            start_ = now_us;
            active_ = true;
            return Result::started;
        }
        if (!active_) return Result::ignored;
        active_ = false;
        const std::uint32_t width = now_us - start_;
        if (width < minimum_) return Result::too_short;
        if (width > maximum_) return Result::too_long;
        latest_ = width;
        return Result::valid;
    }

    std::uint32_t latest_us() const { return latest_; }
    void reset() { active_ = false; latest_ = 0; }

private:
    std::uint32_t minimum_, maximum_, start_ = 0, latest_ = 0;
    bool active_ = false;
};

int main() {
    using R = PulseMonitor::Result;
    PulseMonitor monitor(100, 10000);

    assert(monitor.edge(true, 20) == R::ignored);
    std::cout << "PASS: unmatched rising edge\n";
    assert(monitor.edge(false, 1000) == R::started);
    assert(monitor.edge(true, 3500) == R::valid && monitor.latest_us() == 2500);
    std::cout << "PASS: 2500 us pulse\n";
    assert(monitor.edge(false, 4000) == R::started);
    assert(monitor.edge(false, 4010) == R::ignored);
    assert(monitor.edge(true, 4200) == R::valid && monitor.latest_us() == 200);
    std::cout << "PASS: duplicate falling edge\n";
    assert(monitor.edge(false, 5000) == R::started);
    assert(monitor.edge(true, 5050) == R::too_short && monitor.latest_us() == 200);
    std::cout << "PASS: short pulse rejected\n";
    assert(monitor.edge(false, 6000) == R::started);
    assert(monitor.edge(true, 16001) == R::too_long && monitor.latest_us() == 200);
    std::cout << "PASS: long pulse rejected\n";
    assert(monitor.edge(false, 0xffffff00u) == R::started);
    assert(monitor.edge(true, 0x00000300u) == R::valid && monitor.latest_us() == 1024);
    std::cout << "PASS: 32-bit timestamp wrap\n";
    assert(monitor.edge(false, 20000) == R::started);
    monitor.reset();
    assert(monitor.edge(true, 20500) == R::ignored && monitor.latest_us() == 0);
    std::cout << "PASS: reset clears pending pulse\n";
    assert(monitor.edge(false, 30000) == R::started);
    assert(monitor.edge(true, 30100) == R::valid && monitor.latest_us() == 100);
    assert(monitor.edge(false, 40000) == R::started);
    assert(monitor.edge(true, 50000) == R::valid && monitor.latest_us() == 10000);
    std::cout << "PASS: inclusive width limits\n";
}
