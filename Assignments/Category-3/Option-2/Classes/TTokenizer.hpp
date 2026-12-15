//
// Created by Lande on 14.12.2026.
//

#ifndef IKT203_ALGORITHMS_DATASTRUCTURE_TOKENIZER_H
#define IKT203_ALGORITHMS_DATASTRUCTURE_TOKENIZER_H
#include <stdexcept>
#include <cctype>
#include <string>

#include "DataStructures/TLinkedList.hpp"

enum class ETokenType {
    Number,
    Variable,
    Function,
    Operator,
    LeftParenthesis,
    RightParenthesis,
    End
};

struct TToken {
    ETokenType type;
    std::string text;
    double value = 0.0;
};

// Returns a list that owns its tokens. The caller must delete it.
// The list always ends with an End token.
inline TLinkedList<TToken>* Tokenize(const std::string& text) {
    auto* tokens = new TLinkedList<TToken>(true);

    try {
        for (int i = 0; i < text.size();) {
            char c = text[i];
            if (std::isspace(c)) { // ignore spaces
               i++;
            }

            // Numbers
            else if (std::isdigit(c) || c == '.') {
                std::string number;
                while (i < text.size() && (std::isdigit(text[i]) || text[i] == '.')) {
                    number += text[i];
                    i++;
                }
                tokens->Append(new TToken{ETokenType::Number, number, std::stod(number)});
            }
            // Words (variables or functions)
            else if (std::isalpha(c)) {
                std::string word;
                while (i < text.size() && (std::isalnum(text[i]) || text[i] == '_')) {
                    word += text[i];
                    i++;
                }

                if (word == "ln" || word == "log" || word == "exp") {
                    tokens->Append(new TToken{ETokenType::Function, word});
                } else {
                    tokens->Append(new TToken{ETokenType::Variable, word});
                }
            }

            // Operators (+, -, *, /, ^)
            else if (c == '+' || c == '-' || c == '*' || c == '/' || c == '^') {
                tokens->Append(new TToken{ETokenType::Operator, std::string(1, c)});
                i++;
            }

            // Parentheses
            else if (c == '(') {
                tokens->Append(new TToken{ETokenType::LeftParenthesis, std::string(1, c)});
                i++;
            }
            else if (c == ')') {
                tokens->Append(new TToken{ETokenType::RightParenthesis, std::string(1, c)});
                i++;
            }
            else {
                throw std::runtime_error(std::string("Unknown character: ") + c);
            }
        }
    } catch (...) {
        delete tokens; // Frees the tokens read so far
        throw;
    }
    // End of input to simplify parsing
    tokens->Append(new TToken{ETokenType::End, "End of input"});
    return tokens;
}

#endif //IKT203_ALGORITHMS_DATASTRUCTURE_TOKENIZER_H
