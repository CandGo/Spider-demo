#include <fstream>
#include <iostream>
#include <regex>
#include <string>
#include <unordered_set>

// A small fixture reader, not a general-purpose HTML parser. Each quoted
// href must fit on one line. The targets are treated as text, never opened.
int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "Usage: spider-offline <local.html>\n";
        return 2;
    }
    std::ifstream input(argv[1]);
    if (!input) {
        std::cerr << "Cannot open file: " << argv[1] << '\n';
        return 1;
    }

    const std::regex link(R"re(<a\b[^>]*?\shref\s*=\s*(["'])([^"']+)\1)re",
                          std::regex::icase);
    std::unordered_set<std::string> seen;
    std::string line;
    while (std::getline(input, line)) {
        for (std::sregex_iterator it(line.begin(), line.end(), link), end; it != end; ++it) {
            seen.insert((*it)[2].str());
        }
    }
    if (input.bad()) {
        std::cerr << "Read failed: " << argv[1] << '\n';
        return 1;
    }
    std::cout << "Unique links: " << seen.size() << '\n';
    return 0;
}
