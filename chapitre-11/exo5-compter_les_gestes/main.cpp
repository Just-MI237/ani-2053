#include <iostream>
#include <sstream>
#include <string>

static std::string format_duration(long long total_seconds) {
    const long long minutes = total_seconds / 60;
    const long long seconds = total_seconds % 60;
    std::string out = std::to_string(minutes) + ":";
    if (seconds < 10) {
        out += '0';
    }
    out += std::to_string(seconds);
    return out;
}

int main() {
    bool in_task = false;
    std::string task_name;
    long long task_start = 0;
    long long task_min = 0;
    long long task_per_day = 0;
    long long task_gestures = 0;
    long long task_wait = 0;
    long long total_day_seconds = 0;

    std::string line;
    while (std::getline(std::cin, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        std::istringstream iss(line);
        long long t = 0;
        std::string cmd;
        if (!(iss >> t >> cmd)) {
            continue;
        }

        if (cmd == "DEBUT") {
            in_task = true;
            iss >> task_name >> task_min >> task_per_day;
            task_start = t;
            task_gestures = 0;
            task_wait = 0;
        } else if (cmd == "FIN") {
            std::string fin_name;
            iss >> fin_name;
            if (in_task) {
                const long long extra = (task_gestures > task_min) ? (task_gestures - task_min) : 0;
                const long long duration = t - task_start;
                const long long day_seconds = (task_wait * task_per_day) / 1000;
                total_day_seconds += day_seconds;

                std::cout << task_name
                          << " GESTES " << task_gestures
                          << " EN_TROP " << extra
                          << " DUREE " << duration
                          << " ATTENTE " << task_wait
                          << " JOUR " << format_duration(day_seconds) << '\n';
                in_task = false;
            }
        } else if (cmd == "CLIC" || cmd == "TOUCHE" || cmd == "MOLETTE" || cmd == "GLISSE") {
            if (in_task) {
                ++task_gestures;
            }
        } else if (cmd == "ATTENTE") {
            long long d = 0;
            iss >> d;
            if (in_task) {
                task_wait += d;
            }
        }
    }

    if (in_task) {
        std::cout << task_name << " INACHEVEE\n";
    }

    std::cout << "TOTAL_JOUR " << format_duration(total_day_seconds) << '\n';

    return 0;
}
