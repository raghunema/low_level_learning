#include <memory>
#include <iostream>
#include <unordered_map>
#include <string>

#include "db.cpp"

class TrieNode {
    public:
        char ch;
        bool is_end = false;
        std::unordered_map<char, std::unique_ptr<TrieNode>> children;

        explicit TrieNode(char ch) : ch(ch) {};

        void print_trienode_char(void) { 
            std::cout << this->ch << '\n';
        };

        // apparently this is ineffecient since it does 3 hash looks up 
        // (review from claude) - need to see how to make faster?
        TrieNode* add_get_child(char ch) {
            if (!children.contains(ch)) {
                children[ch] = std::make_unique<TrieNode>(ch);   
            }

            return children[ch].get();
        }

        //don't want to accidentally add?
        TrieNode* get_child(char ch) {
            return children[ch].get();
        }

        void insert(const std::string& word) {
            TrieNode* curr = this;
            
            for (char ch : word) {
                curr = curr->add_get_child(ch);
                //curr->print_trienode_char();
            }
             
            curr->is_end = true;
        }
    
        TrieNode* get(const std::string& word) {
            TrieNode* curr = this;

            for (char ch : word) {
                if (curr->children.contains(ch)) {
                    curr = curr->get_child(ch);
                } else {
                    return nullptr;
                }
            }

           return curr;
        }

        bool search(const std::string& word) {
            TrieNode* curr = this->get(word);
            if (curr && curr->is_end) {
                return true;
            } 
            return false;
        }

        bool prefix(const std::string& word) {
            TrieNode* curr = this->get(word);
            if (curr) {
                return true;
            } 
            return false;
        }
};

int main(void) {

    auto root = std::make_unique<TrieNode>('\0');

    // char* w1 = "hellox";
    // std::cout << w1 << (root->search(w1) ? " Found\n" : " Not Found\n");

    auto db = std::make_unique<WORD_DB>();

    std::vector<WordRow> words = db->select_all();
    for (const auto& v : words) {
        std::cout << v.id << ": " <<  v.word << " " << v.count << std::endl;
        root->insert(v.word);
    }

    for (const char* w : {"hello", "hell", "hero", "her", "wow"}) {
        std::cout << w << (root->search(w) ? " Found\n" : " Not Found\n");
    } 

    std::string input;
    while (input != "q\n") {

        std::getline(std::cin, input);
        bool full_word = root->search(input);
        bool prefix = root->prefix(input);

        std::cout << input << (full_word ? " Found\n" : " Not Found\n");
        std::cout << input << (prefix ? " Prefix Found\n" : " Prefix Not Found\n");

        if (!full_word) {
            root->insert(input);
            db->upsert_word(input.c_str());
        }
    
    };
    
    return 0;
}