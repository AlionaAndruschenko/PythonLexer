#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cctype>
#include <unordered_set>
#include <regex>
#include <iterator>


enum class TokenType {
    NUMBER,
    STRING,
    COMMENT,
    KEYWORD,
    OPERATOR,
    DELIMITER,
    IDENTIFIER,
    ERROR
};


const std::unordered_set<std::string> keywords = {
    "False", "None", "True", "and", "as", "assert", "async", "await", "break",
    "class", "continue", "def", "del", "elif", "else", "except", "finally",
    "for", "from", "global", "if", "import", "in", "is", "lambda", "nonlocal",
    "not", "or", "pass", "raise", "return", "try", "while", "with", "yield"
};


std::string tokenTypeToString(TokenType type) {
    switch (type) {
    case TokenType::NUMBER:     return "NUMBER";
    case TokenType::STRING:     return "STRING";
    case TokenType::COMMENT:    return "COMMENT";
    case TokenType::KEYWORD:    return "KEYWORD";
    case TokenType::OPERATOR:   return "OPERATOR";
    case TokenType::DELIMITER:  return "DELIMITER";
    case TokenType::IDENTIFIER: return "IDENTIFIER";
    case TokenType::ERROR:      return "ERROR";
    default:                    return "UNKNOWN";
    }
}


std::vector<std::pair<std::string, TokenType>> tokenize(const std::string& code) {
    std::vector<std::pair<std::string, TokenType>> tokens;

    
    std::vector<std::pair<std::regex, TokenType>> patterns = {
        
        {std::regex(R"(#[^\n]*)"), TokenType::COMMENT},

        
        {std::regex(R"((\"(?:[^\"\\]|\\.)*\")|(\'(?:[^\'\\]|\\.)*\'))"), TokenType::STRING},

        
        {std::regex(R"(\b0[xX][0-9a-fA-F]+)"), TokenType::NUMBER},

        
        {std::regex(R"(\b[0-9]*\.?[0-9]+([eE][+-]?[0-9]+)?)"), TokenType::NUMBER},

        
        {std::regex(R"(\b[0-9]+)"), TokenType::NUMBER},

        
        {std::regex(R"(\*\*|//=?|<<=?|>>=?|==|!=|<=|>=|[-+*/%&|^~<>!=])"), TokenType::OPERATOR},

       
        {std::regex(R"([()\[\]{}.,:;])"), TokenType::DELIMITER},

        
        {std::regex(R"(\b[a-zA-Z_][a-zA-Z0-9_]*)"), TokenType::IDENTIFIER},

      
        {std::regex(R"(\s+)"), TokenType::ERROR}, 

       
        {std::regex(R"(.)"), TokenType::ERROR}
    };

    std::string remaining = code;
    std::smatch match;

    while (!remaining.empty()) {
        bool matched = false;
        for (const auto& [pattern, type] : patterns) {
            if (std::regex_search(remaining, match, pattern, std::regex_constants::match_continuous)) {
                std::string tokenStr = match.str();

               
                if (std::regex_match(tokenStr, std::regex(R"(\s+)"))) {
                    remaining = match.suffix().str();
                    matched = true;
                    break;
                }

               
                TokenType actualType = type;
                if (type == TokenType::IDENTIFIER && keywords.count(tokenStr)) {
                    actualType = TokenType::KEYWORD;
                }

                tokens.emplace_back(tokenStr, actualType);
                remaining = match.suffix().str();
                matched = true;
                break;
            }
        }

        if (!matched) {
            
            tokens.emplace_back(std::string(1, remaining[0]), TokenType::ERROR);
            remaining = remaining.substr(1);
        }
    }

    return tokens;
}


int main() {
    std::string filename;
    std::cout << "Enter the name of the Python file to analyze: ";
    std::getline(std::cin, filename);

    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file '" << filename << "'\n";
        return 1;
    }

   
    std::string code(
        (std::istreambuf_iterator<char>(file)),
        (std::istreambuf_iterator<char>())
    );
    file.close();

 
    auto tokens = tokenize(code);

    
    std::cout << "\n--- Lexical Analysis Result ---\n";
    for (const auto& [token, type] : tokens) {
        std::cout << "<\"" << token << "\", " << tokenTypeToString(type) << ">\n";
    }

    std::cout << "\nAnalysis completed.\n";
    return 0;
}