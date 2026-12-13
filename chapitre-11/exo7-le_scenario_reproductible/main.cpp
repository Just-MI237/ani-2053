#include <cctype>
#include <iostream>
#include <set>
#include <string>
#include <vector>

namespace {

bool parse_int(const std::string& s, long long& out) {
    if (s.empty()) {
        return false;
    }
    std::size_t pos = 0;
    if (s[0] == '-' || s[0] == '+') {
        pos = 1;
        if (pos == s.size()) {
            return false;
        }
    }
    for (std::size_t i = pos; i < s.size(); ++i) {
        if (!std::isdigit(static_cast<unsigned char>(s[i]))) {
            return false;
        }
    }
    try {
        std::size_t idx = 0;
        long long val = std::stoll(s, &idx, 10);
        if (idx != s.size()) {
            return false;
        }
        out = val;
        return true;
    } catch (...) {
        return false;
    }
}

std::vector<std::string> split_all(const std::string& s, char delim) {
    std::vector<std::string> parts;
    if (s.empty()) {
        return parts;
    }
    std::size_t start = 0;
    while (true) {
        std::size_t pos = s.find(delim, start);
        if (pos == std::string::npos) {
            parts.push_back(s.substr(start));
            break;
        }
        parts.push_back(s.substr(start, pos - start));
        start = pos + 1;
    }
    return parts;
}

struct PanAction {
    bool set = false;
    long long n = 0;
    std::string dx;
    std::string dy;
};

struct ZoomAction {
    bool set = false;
    long long n = 0;
    std::string f;
    std::string px;
    std::string py;
};

struct DropAction {
    long long n = 0;
    std::string px;
    std::string py;
    std::string path;
};

struct ClickAction {
    long long n = 0;
    std::string px;
    std::string py;
};

struct MoveAction {
    bool set = false;
    long long n = 0;
    std::string dx;
    std::string dy;
};

struct PackAction {
    bool set = false;
    long long n = 0;
};

struct GridAction {
    bool set = false;
    long long n = 0;
    std::string v;
};

} // namespace

int main() {
    constexpr std::size_t kMaxList = 8;

    PanAction pan;
    ZoomAction zoom;
    std::vector<DropAction> drops;
    std::vector<ClickAction> clicks;
    MoveAction move;
    PackAction pack;
    GridAction grid;
    std::vector<long long> shots;

    bool has_exit = false;
    long long exit_frame = 0;
    long long ignores = 0;

    std::string line;
    while (std::getline(std::cin, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.empty()) {
            continue;
        }
        std::size_t eq = line.find('=');
        if (eq == std::string::npos) {
            continue;
        }
        std::string name = line.substr(0, eq);
        std::string val = line.substr(eq + 1);

        if (name == "NK_AGENT_SHOT") {
            std::vector<std::string> items = split_all(val, ',');
            for (const std::string& item : items) {
                long long n = 0;
                if (!parse_int(item, n) || shots.size() >= kMaxList) {
                    ++ignores;
                } else {
                    shots.push_back(n);
                }
            }
        } else if (name == "NK_AGENT_EXIT") {
            long long n = 0;
            if (!parse_int(val, n)) {
                ++ignores;
            } else {
                has_exit = true;
                exit_frame = n;
            }
        } else if (name == "NK_AGENT_PAN") {
            std::vector<std::string> fields = split_all(val, ':');
            long long n = 0;
            if (fields.size() < 3 || !parse_int(fields[0], n) || fields[1].empty() || fields[2].empty()) {
                ++ignores;
            } else {
                pan.set = true;
                pan.n = n;
                pan.dx = fields[1];
                pan.dy = fields[2];
            }
        } else if (name == "NK_AGENT_ZOOM") {
            std::vector<std::string> fields = split_all(val, ':');
            long long n = 0;
            if (fields.size() < 4 || !parse_int(fields[0], n) || fields[1].empty() || fields[2].empty() || fields[3].empty()) {
                ++ignores;
            } else {
                zoom.set = true;
                zoom.n = n;
                zoom.f = fields[1];
                zoom.px = fields[2];
                zoom.py = fields[3];
            }
        } else if (name == "NK_AGENT_DROP") {
            std::vector<std::string> items = split_all(val, ';');
            for (const std::string& item : items) {
                std::size_t c1 = item.find(':');
                std::size_t c2 = (c1 != std::string::npos) ? item.find(':', c1 + 1) : std::string::npos;
                std::size_t c3 = (c2 != std::string::npos) ? item.find(':', c2 + 1) : std::string::npos;
                if (c3 == std::string::npos) {
                    ++ignores;
                    continue;
                }
                std::string f0 = item.substr(0, c1);
                std::string px = item.substr(c1 + 1, c2 - c1 - 1);
                std::string py = item.substr(c2 + 1, c3 - c2 - 1);
                std::string path = item.substr(c3 + 1);
                long long n = 0;
                if (!parse_int(f0, n) || px.empty() || py.empty() || path.empty() || drops.size() >= kMaxList) {
                    ++ignores;
                } else {
                    drops.push_back(DropAction{n, px, py, path});
                }
            }
        } else if (name == "NK_AGENT_CLICK") {
            std::vector<std::string> items = split_all(val, ';');
            for (const std::string& item : items) {
                std::vector<std::string> fields = split_all(item, ':');
                long long n = 0;
                if (fields.size() < 3 || !parse_int(fields[0], n) || fields[1].empty() || fields[2].empty() || clicks.size() >= kMaxList) {
                    ++ignores;
                } else {
                    clicks.push_back(ClickAction{n, fields[1], fields[2]});
                }
            }
        } else if (name == "NK_AGENT_MOVE") {
            std::vector<std::string> fields = split_all(val, ':');
            long long n = 0;
            if (fields.size() < 3 || !parse_int(fields[0], n) || fields[1].empty() || fields[2].empty()) {
                ++ignores;
            } else {
                move.set = true;
                move.n = n;
                move.dx = fields[1];
                move.dy = fields[2];
            }
        } else if (name == "NK_AGENT_PACK") {
            long long n = 0;
            if (!parse_int(val, n)) {
                ++ignores;
            } else {
                pack.set = true;
                pack.n = n;
            }
        } else if (name == "NK_AGENT_GRID") {
            std::vector<std::string> fields = split_all(val, ':');
            long long n = 0;
            if (fields.size() < 2 || !parse_int(fields[0], n) || fields[1].empty()) {
                ++ignores;
            } else {
                grid.set = true;
                grid.n = n;
                grid.v = fields[1];
            }
        }
    }

    const bool active_exit = has_exit && (exit_frame > 0);
    const long long last_tour = active_exit ? (exit_frame - 1) : 0;

    auto tour_allowed = [&](long long t) -> bool {
        if (t < 0) {
            return false;
        }
        return !active_exit || (t <= last_tour);
    };

    long long total_kept = 0;
    std::set<long long> active_tours;

    auto register_action = [&](long long n) {
        ++total_kept;
        if (n > 0 && tour_allowed(n)) {
            active_tours.insert(n);
        }
    };

    if (pan.set) {
        register_action(pan.n);
    }
    if (zoom.set) {
        register_action(zoom.n);
    }
    for (const DropAction& d : drops) {
        register_action(d.n);
    }
    for (const ClickAction& c : clicks) {
        register_action(c.n);
    }
    if (move.set) {
        register_action(move.n);
    }
    if (pack.set) {
        register_action(pack.n);
    }
    if (grid.set) {
        register_action(grid.n);
    }
    for (long long s : shots) {
        ++total_kept;
        if (s > 0 && tour_allowed(s - 1)) {
            active_tours.insert(s - 1);
        }
    }

    long long fired = 0;
    for (long long t : active_tours) {
        if (t > 0) {
            if (pan.set && pan.n == t) {
                std::cout << "TOUR " << t << " PAN " << pan.dx << ' ' << pan.dy << '\n';
                ++fired;
            }
            if (zoom.set && zoom.n == t) {
                std::cout << "TOUR " << t << " ZOOM " << zoom.f << ' ' << zoom.px << ' ' << zoom.py << '\n';
                ++fired;
            }
            for (const DropAction& d : drops) {
                if (d.n == t) {
                    std::cout << "TOUR " << t << " DEPOT " << d.path << ' ' << d.px << ' ' << d.py << '\n';
                    ++fired;
                }
            }
            for (const ClickAction& c : clicks) {
                if (c.n == t) {
                    std::cout << "TOUR " << t << " CLIC " << c.px << ' ' << c.py << '\n';
                    ++fired;
                }
            }
            if (move.set && move.n == t) {
                std::cout << "TOUR " << t << " MOVE " << move.dx << ' ' << move.dy << '\n';
                ++fired;
            }
            if (pack.set && pack.n == t) {
                std::cout << "TOUR " << t << " RANGE\n";
                ++fired;
            }
            if (grid.set && grid.n == t) {
                std::cout << "TOUR " << t << " GRILLE " << grid.v << '\n';
                ++fired;
            }
        }
        for (long long s : shots) {
            if (s == t + 1) {
                std::cout << "TOUR " << t << " CAPTURE\n";
                ++fired;
            }
        }
    }

    if (active_exit) {
        std::cout << "ARRET " << last_tour << '\n';
    } else {
        std::cout << "SANS_ARRET\n";
    }
    std::cout << "JAMAIS " << (total_kept - fired) << '\n';
    std::cout << "IGNORES " << ignores << '\n';

    return 0;
}
