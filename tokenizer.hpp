#ifndef TOKENIZER_HPP
#define TOKENIZER_HPP
#include <string>
#include <vector>
#include <iostream>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <fstream>
#include <utility>
#include <unordered_map>



struct Piece {
    std::string text;
    int id = 0;
    float encoded = 0.0f;
};

struct Token {
    std::string sentence;
    std::string normalized; // sets every thing to lower case
    std::vector<std::string> splitting; // splits the sentence into words
    std::vector<std::pair<std::string, std::vector<Piece>>> tokening;   
};

class Tokenizer {
public:
    Tokenizer();
    void inputs(Token& token); // takes the input sentence and stores it in the token
    void normalizeSplit(Token& token); // sets every thing to lower case and splits the sentence into words
    void tokenizeAndFloatencoding(Token& token); // tokenizes the sentence and encodes the id and position into a float
    void print(const Token& token) const; // prints the token

    std::vector<std::string> subwordSplit(const std::string& word) const; // splits the word into subwords like "apple" -> ["app", "le"]
    int idFor (const std::string& peice) const;
    static float encode(int id, int position, int total); // encodes the id and position into a single float
    static void decode(float encoded, int& id, int& position, int total); // decodes the float into id and position
private:
    std::unordered_map<std::string, int> vocab;
};


#endif // TOKENIZER_HPP

