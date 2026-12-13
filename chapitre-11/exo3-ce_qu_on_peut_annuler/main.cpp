#include <iostream>
#include <string>
#include <vector>

int main() {
    std::vector<std::string> expected_stack;
    std::vector<std::string> tool_traits;

    long long trait_num = 0;
    long long annule_num = 0;
    long long justes = 0;
    long long riens = 0;
    long long trahis = 0;
    long long total_ops = 0;

    std::string op;
    while (std::cin >> op) {
        if (op == "DEPOSE" || op == "DEPLACE" || op == "SUPPRIME" || op == "MIROIR") {
            std::string nom;
            std::cin >> nom;
            expected_stack.push_back(op + " " + nom);
            ++total_ops;
        } else if (op == "RANGE") {
            expected_stack.push_back("RANGE");
            ++total_ops;
        } else if (op == "TRAIT") {
            ++trait_num;
            std::string label = "TRAIT " + std::to_string(trait_num);
            expected_stack.push_back(label);
            tool_traits.push_back(label);
            ++total_ops;
        } else if (op == "EFFACE") {
            expected_stack.push_back("EFFACE");
            tool_traits.clear();
            ++total_ops;
        } else if (op == "ANNULE") {
            ++annule_num;

            std::string x = "AUCUNE";
            if (!expected_stack.empty()) {
                x = expected_stack.back();
                expected_stack.pop_back();
            }

            std::string y = "RIEN";
            if (!tool_traits.empty()) {
                y = tool_traits.back();
                tool_traits.pop_back();
            }

            std::string verdict;
            if (x == y || (x == "AUCUNE" && y == "RIEN")) {
                verdict = "JUSTE";
                ++justes;
            } else if (y == "RIEN") {
                verdict = "RIEN";
                ++riens;
            } else {
                verdict = "TRAHI";
                ++trahis;
            }

            std::cout << "ANNULE " << annule_num
                      << " ATTENDU " << x
                      << " OBTENU " << y
                      << ' ' << verdict << '\n';
        }
    }

    std::cout << "JUSTES " << justes << '\n';
    std::cout << "RIENS " << riens << '\n';
    std::cout << "TRAHIS " << trahis << '\n';
    std::cout << "ANNULABLES " << trait_num << " SUR " << total_ops << '\n';

    return 0;
}
