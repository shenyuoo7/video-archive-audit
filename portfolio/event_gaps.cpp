#include <algorithm>
#include <charconv>
#include <cstdint>
#include <iostream>
#include <set>
#include <sstream>
#include <string>
#include <string_view>
#include <tuple>
#include <vector>

struct Event {
    std::int64_t monitor, id, start, end;
};

int main(int argc, char** argv) {
    std::int64_t tolerance{};
    if (argc != 2) {
        std::cerr << "usage: event_gaps TOLERANCE_MS < events.tsv\n";
        return 2;
    }
    const std::string_view argument(argv[1]);
    const auto parsed = std::from_chars(argument.begin(), argument.end(), tolerance);
    if (parsed.ec != std::errc{} || parsed.ptr != argument.end() || tolerance < 0) {
        std::cerr << "TOLERANCE_MS must be a nonnegative integer\n";
        return 2;
    }
    std::vector<Event> events;
    std::set<std::int64_t> ids;
    std::string line;
    unsigned line_number = 0;
    while (std::getline(std::cin, line)) {
        ++line_number;
        std::istringstream row(line);
        Event event{};
        std::string extra;
        if (!(row >> event.monitor >> event.id >> event.start >> event.end) ||
            (row >> extra) || event.monitor <= 0 || event.id <= 0 || event.start < 0 ||
            event.end <= event.start || !ids.insert(event.id).second) {
            std::cerr << "invalid event record on line " << line_number << '\n';
            return 2;
        }
        events.push_back(event);
    }
    if (std::cin.bad()) {
        std::cerr << "cannot read event records\n";
        return 2;
    }
    std::sort(events.begin(), events.end(), [](const Event& lhs, const Event& rhs) {
        return std::tie(lhs.monitor, lhs.start, lhs.id) < std::tie(rhs.monitor, rhs.start, rhs.id);
    });
    std::cout << "monitor_id\tprevious_event\tnext_event\tgap_start_ms\tgap_end_ms\tgap_ms\n";
    Event covered{};
    for (const auto& event : events) {
        if (event.monitor != covered.monitor) {
            covered = event;
            continue;
        }
        const auto gap = event.start - covered.end;
        if (gap > tolerance) {
            std::cout << event.monitor << '\t' << covered.id << '\t' << event.id << '\t'
                      << covered.end << '\t' << event.start << '\t' << gap << '\n';
        }
        if (event.end > covered.end) {
            covered = event;
        }
    }
}
