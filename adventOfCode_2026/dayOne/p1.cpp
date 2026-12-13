#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <string>
#include <unordered_map>

int main (void) {

    //read input
    std::ifstream file("input.txt");

    std::unordered_map<int, int> id_counts;

    if (!file.is_open()) {
        std::cerr << "Error opening file";
        return 1;
    }

    std::string line;
    while (std::getline(file, line)) {
        int id = std::stoi(line);

        if (id_counts.contains(id)) {
            id_counts[id]++;
        } else {
            id_counts[id] = 1;
        }
    }

    std::vector<std::pair<int, int>> id_count_pairs(id_counts.begin(), id_counts.end());
    std::sort(id_count_pairs.begin(), id_count_pairs.end(), [](const auto& a, const auto& b) {
        return a.second > b.second;
    });

   for (std::pair<int,int> n : id_count_pairs) {
        std::cout << "(" << n.first << "," << n.second << ")\n";
   }

   u_int64_t answer = 0;
   for (int i = 0; i < 3; i++) {
        std::pair<int,int> id = id_count_pairs[i];
        if (i == 0) {
            answer = id.first;
        } else {
            answer *= id.first;
        }
   }

   std::cout << "answer: " << answer << '\n';

    return 0;
}