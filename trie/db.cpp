#include <sqlite3.h>
#include <iostream>
#include <string>
#include <vector>

struct WordRow {
    int id;
    std::string word;
    int count;
};

class WORD_DB {
    public: 
        int exit;
        char* messaggeError;

        //open connection so all queries don't need it
        WORD_DB() {
            //how to have a persistant sql connection?
            exit = sqlite3_open(db_name, &word_db);

            if (exit) {
                std::cerr << "Error open DB " << sqlite3_errmsg(word_db) << std::endl;
                sqlite3_close(word_db);
            } else {
                std::cout << "Opened Database Successfully!" << std::endl;
                create_table();
            }
        }

        //destructor to autoclose sql
        ~WORD_DB() {
            sqlite3_close(word_db);
        }

        int create_table(void) {
            std::string create_table = "CREATE TABLE IF NOT EXISTS words (ID INTEGER PRIMARY KEY NOT NULL, word TEXT UNIQUE NOT NULL, count INT NOT NULL DEFAULT 1);";
            exit = sqlite3_exec(word_db, create_table.c_str(), NULL, 0, &messaggeError);

            if (exit != SQLITE_OK) {
                std::cerr << "Error Create Table" << std::endl;
                sqlite3_free(messaggeError);
                return -1;
            }
            else {
                std::cout << "Table created Successfully" << std::endl;
            }
            return 0;
        };

        int upsert_word(const char* word) {

            //write actual statement
            std::string upsert_word = "INSERT INTO words (word) VALUES (?) ON CONFLICT (word) DO UPDATE SET count = count + 1";
            sqlite3_stmt *upsert_word_stmt = nullptr;

            //compile in into bytecode?
            if (sqlite3_prepare_v2(word_db, upsert_word.c_str(), -1, &upsert_word_stmt, nullptr) != SQLITE_OK) {
                std::cerr << "Upsert new word statement prepare failed " << sqlite3_errmsg(word_db) << std::endl;
                sqlite3_close(word_db);
                return 1;
            } else {
                std::cout << "Upsert new word statement prepared successfully" << std::endl;
            }
           
            //add varables into the paramertized statement
            sqlite3_bind_text(upsert_word_stmt, 1, word, -1, SQLITE_TRANSIENT);
            // sqlite3_bind_int(upsert_word_stmt, 2, 1);

            if (sqlite3_step(upsert_word_stmt) != SQLITE_DONE) {
                std::cerr << "Upsert failed: " << sqlite3_errmsg(word_db) << std::endl;
            }

            //clean up?
            sqlite3_finalize(upsert_word_stmt);

            return 0;
        }

        std::vector<WordRow> select_all() {
            std::vector<WordRow> rows;

            std::string select_all = "SELECT id, word, count FROM words";
            sqlite3_stmt *select_all_stmt = nullptr;

            if (sqlite3_prepare_v2(word_db, select_all.c_str(), -1, &select_all_stmt, nullptr) != SQLITE_OK) {
                std::cerr << "Select all statement prepare failed " << sqlite3_errmsg(word_db) << std::endl;
                sqlite3_close(word_db);
                return rows;
            };

            while (sqlite3_step(select_all_stmt) == SQLITE_ROW) {
                WordRow r;
                
                r.id = sqlite3_column_int(select_all_stmt, 0);
                
                const unsigned char* text = sqlite3_column_text(select_all_stmt, 1);
                r.word = text ? reinterpret_cast<const char*>(text) : "";
               
                r.count = sqlite3_column_int(select_all_stmt, 2);
                rows.push_back(std::move(r));
            };

            sqlite3_finalize(select_all_stmt);

            std::cout << "Getting all words from db" << std::endl;

            return rows;
        }

    private:
        sqlite3* word_db = nullptr;
        const char* db_name = "words.db";
};