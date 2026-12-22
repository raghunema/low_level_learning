#include <memory>
#include <iostream>
#include <unordered_map>
#include <string>

#include "db.cpp"

class TrieNode {
    public:
        char ch;
        bool is_end = false;
        int count;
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

        void insert(const std::string& word, int count) {
            TrieNode* curr = this;
            
            for (char ch : word) {
                curr = curr->add_get_child(ch);
                //curr->print_trienode_char();
            }
             
            curr->count = count;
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
        };

        std::vector<std::string> prefix(const std::string& prefix) {
    
            std::string curr_word = prefix;
            curr_word.pop_back();

            TrieNode* prefix_root = get(prefix);
            std::vector<std::string> k_words{};

            if (prefix_root != nullptr) {
                k_words = *prefix_dfs(prefix_root, curr_word, &k_words);
            }

            return k_words;
        };

        std::vector<std::string>* prefix_dfs(TrieNode* curr, std::string curr_word, std::vector<std::string>* k_words) {
            curr_word.push_back(curr->ch);

            if (curr->is_end) {
                k_words->push_back(curr_word);
            }

            for (const auto& [ch, node]  : curr->children) {
                prefix_dfs(node.get(), curr_word, k_words);
            }

            return k_words;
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
        root->insert(v.word, v.count);
    }

    for (const char* w : {"hello", "hell", "hero", "her", "wow"}) {
        std::cout << w << (root->search(w) ? " Found\n" : " Not Found\n");
    } 

    std::string input;
    while (input != "q\n") {

        std::getline(std::cin, input);
        bool full_word = root->search(input);
        std::vector<std::string> prefix = root->prefix(input);

        std::cout << input << (full_word ? " Found\n" : " Not Found\n");
        //std::cout << input << (prefix.size() ? " Prefix Found\n" : " Prefix Not Found\n");

        // if (!full_word) {
        //     root->insert(input, 1);
        //     db->upsert_word(input.c_str());
        // }

        for (std::string w : prefix) {
            std::cout << w << " prefix found" << std::endl;
        }
    
    };
    
    return 0;
}