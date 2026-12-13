#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>


int main() {

    std::ifstream file("input.txt");
    if (!file.is_open()) {
        std::cerr << "Error opening file";
        return 1;
    }

    std::string line;
    std::getline(file, line);
    std::cout << line;

    //treat this as an array (make array instead)??
    //std::string base_pattern = "roygbv";
    std::unordered_map<char, int> letter_map = {
        {'r', 0}, 
        {'o', 1},
        {'y', 2},
        {'g', 3},
        {'b', 4},
        {'v', 5}
    };

    //you could also make a map of each letter-letter pair and record distance to get O(1) lookup time

    uint32_t total = 0;
    char curr = 'r';

    for (int i = 0; i < line.length(); i++) {
        char next = line[i];
        int dist = 0;
        
        if (curr == next) {
            dist = 6;
        } else {
            int curr_pos = letter_map[curr]; 
            int next_pos = letter_map[next];
            
            if (next_pos - curr_pos < 0) {
                dist = next_pos - curr_pos + 6; //wrap around??
            } else {
                dist = next_pos - curr_pos;
            }
        }

        //std::cout << "(" << curr << ", " << next << "): " << dist << '\n';

        curr = next; //move up letters
        total += dist; 
    }

    std::cout << "total distance: " << total << '\n';
    
    return 0;
}