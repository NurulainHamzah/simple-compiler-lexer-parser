/*
	 * Compiler Implementation Assignment
	 * Program: SimpleCompiler
	 
	 * Description:
	 * This program implements the lexical and syntax analysis phases of a compiler for a simple programming language.
	 * The objective is to translate source code into meaningful language constructs and validate their syntax.
	 * The implemented compiler focuses on the crucial stages of lexical and syntax analysis.
	 
	 * Developers:
	 * - NURULAIN BINTI HAMZAH
	 * - NUR AINNA BINTI AZIZAN
	 * - FATIN SHAHIRAH BINTI SHARIFUDDIN
	 * - NABIHAH ASIAH BINTI MOHD SUKRI
 */


// Header files
#include <iostream>      // Input/output operations
#include <cstring>       // C-style string manipulation functions
#include <vector>        // Dynamic array container
#include <cctype>        // Character classification and manipulation functions
#include <string>        // String-related functions and operations
#include <stack>         // Stack container class template
#include <memory>        // Memory management utilities (smart pointers)
#include <unordered_map> // Unordered map container class template

using namespace std;

// ... (Code for lexical part)

// Function to check if a character is a punctuator
bool isPunctuator(char ch) {
	
	// Check for various punctuators
    if (ch == ' ' || ch == '+' || ch == '-' || ch == '*' ||
        ch == '/' || ch == ',' || ch == ';' || ch == '>' ||
        ch == '<' || ch == '=' || ch == '(' || ch == ')' ||
        ch == '[' || ch == ']' || ch == '{' || ch == '}' ||
        ch == '&' || ch == '|') {
        return true;
    }
    return false;
}


// Function to validate if a given string is a valid identifier
bool validIdentifier(char* str) {
    if (str[0] == '0' || str[0] == '1' || str[0] == '2' ||
        str[0] == '3' || str[0] == '4' || str[0] == '5' ||
        str[0] == '6' || str[0] == '7' || str[0] == '8' ||
        str[0] == '9' || isPunctuator(str[0]) == true) {
        return false;
    }

    int i, len = strlen(str);
    if (len == 1) {
        return true;
    } else {
        for (i = 1; i < len; i++) {
            if (isPunctuator(str[i]) == true) {
                return false;
            }
        }
    }
    return true;
}


// Function to check if a character is an operator
bool isOperator(char ch) {
    if (ch == '+' || ch == '-' || ch == '*' ||
        ch == '/' || ch == '>' || ch == '<' ||
        ch == '=' || ch == '|' || ch == '&') {
        return true;
    }
    return false;
}


// Function to check if a given string is a keyword
bool isKeyword(char *str) {
	
	// Compare the string with a list of keywords
    if (!strcmp(str, "if") || !strcmp(str, "else") ||
        !strcmp(str, "while") || !strcmp(str, "do") ||
        !strcmp(str, "break") || !strcmp(str, "continue") ||
        !strcmp(str, "int") || !strcmp(str, "double") ||
        !strcmp(str, "float") || !strcmp(str, "return") ||
        !strcmp(str, "char") || !strcmp(str, "case") ||
        !strcmp(str, "long") || !strcmp(str, "short") ||
        !strcmp(str, "typedef") || !strcmp(str, "switch") ||
        !strcmp(str, "unsigned") || !strcmp(str, "void") ||
        !strcmp(str, "static") || !strcmp(str, "struct") ||
        !strcmp(str, "sizeof") || !strcmp(str,"long") ||
        !strcmp(str, "volatile") || !strcmp(str, "typedef") ||
        !strcmp(str, "enum") || !strcmp(str, "const") ||
        !strcmp(str, "union") || !strcmp(str, "extern") ||
        !strcmp(str, "bool")) {
        return true;
    } else {
        return false;
    }
}


// Function to check if a given string is a number
bool isNumber(char* str) {
    int i, len = strlen(str), numOfDecimal = 0;
    if (len == 0) {
        return false;
    }
    for (i = 0; i < len; i++) {
        if (numOfDecimal > 1 && str[i] == '.') {
            return false;
        } else if (numOfDecimal <= 1) {
            numOfDecimal++;
        }
        if (str[i] != '0' && str[i] != '1' && str[i] != '2' &&
            str[i] != '3' && str[i] != '4' && str[i] != '5' &&
            str[i] != '6' && str[i] != '7' && str[i] != '8' &&
            str[i] != '9' || (str[i] == '-' && i > 0)) {
            return false;
        }
    }
    return true;
}


// Function to check if a given string is a string constant
bool isStringConstant(char* str) {
    int len = strlen(str);
    if (len < 2 || str[0] != '\"' || str[len - 1] != '\"') {
        return false;
    }

    for (int i = 1; i < len - 1; i++) {
        if (str[i] == '\\') {
            // Skip escaped character
            i++;
        } else if (str[i] == '\"') {
            // Double quote found within the string
            return false;
        }
    }

    return true;
}


// Function to extract a substring from a string
char* subString(char* realStr, int l, int r) {
    int i;
    char* str = (char*) malloc(sizeof(char) * (r - l + 2));
    for (i = l; i <= r; i++) {
        str[i - l] = realStr[i];
        str[r - l + 1] = '\0';
    }
    return str;
}


// Function to perform lexical analysis
void parse(char* str) {
    int left = 0, right = 0;
    int len = strlen(str);
    int lineNum = 1;  // Line number counter

    // Create vectors to store different types of tokens
    vector<string> keywords, identifiers, numbers, delimiters, otherOperators, relationalOperators;

    while (right <= len && left <= right) {
        // Skip spaces
        while (str[right] == ' ') {
            right++;
            left = right;
        }

        // Handle comments
        if (str[right] == '/' && str[right + 1] == '/') {
            while (right < len && str[right] != '\n') {
                right++;
            }
            // Move one position beyond the comment
            right++;
            left = right;
            continue; // Skip to the next iteration
        }

        // Check for parentheses, curly braces, square brackets, comma, and semicolon
        if (str[right] == '(' || str[right] == ')' || str[right] == '{' || str[right] == '}'
			|| str[right] == '[' || str[right] == ']' || str[right] == ',' || str[right] == ';') {
            delimiters.push_back(string(1, str[right]) + " at line " + to_string(lineNum));
            right++;
            left = right;
            continue;
        }

        if (isPunctuator(str[right]) == false) {
            right++;
        }

        if (isPunctuator(str[right]) == true && left == right) {
            if (isOperator(str[right]) == true) {
                otherOperators.push_back(string(1, str[right]) + " at line " + to_string(lineNum));
            } else if (isOperator(str[right]) == true && (str[right] == '<' || str[right] == '>')) {
                relationalOperators.push_back(string(1, str[right]) + " at line " + to_string(lineNum));
            }
            right++;
            left = right;
        } else if (isPunctuator(str[right]) == true && left != right || (right == len && left != right)) {
            char* sub = subString(str, left, right - 1);   // extract substring

            if (isKeyword(sub) == true) {
                keywords.push_back(string(sub) + " at line " + to_string(lineNum));
            } else if (isNumber(sub) == true) {
                numbers.push_back(string(sub) + " at line " + to_string(lineNum));
            } else if (validIdentifier(sub) == true && isPunctuator(str[right - 1]) == false) {
                identifiers.push_back(string(sub) + " at line " + to_string(lineNum));
            }

            left = right;
        }

        // Check for newlines to update the line number
        if (str[right] == '\n') {
            lineNum++;
        }
    }

    // Output the summary
    cout << "\n===== Summary =====\n\n";

    cout << "Keywords:\n";
    if (keywords.empty()) {
        cout << "none\n";
    } else {
        for (const auto& keyword : keywords) {
            cout << keyword << '\n';
        }
    }

    cout << "\nIdentifiers:\n";
    if (identifiers.empty()) {
        cout << "none\n";
    } else {
        for (const auto& identifier : identifiers) {
            cout << identifier << '\n';
        }
    }

    cout << "\nNumbers:\n";
    if (numbers.empty()) {
        cout << "none\n";
    } else {
        for (const auto& number : numbers) {
            cout << number << '\n';
        }
    }

    cout << "\nDelimiters:\n";
    if (delimiters.empty()) {
        cout << "none\n";
    } else {
        for (const auto& delimiter : delimiters) {
            cout << delimiter << '\n';
        }
    }

    cout << "\nOperators:\n";
    if (otherOperators.empty()) {
        cout << "none\n";
    } else {
        for (const auto& op : otherOperators) {
            cout << op << '\n';
        }
    }

    cout << "\nRelational Operators:\n";
    if (relationalOperators.empty()) {
        cout << "none\n";
    } else {
        for (const auto& relationalOp : relationalOperators) {
            cout << relationalOp << '\n';
        }
    }
}


// Enum representing the different types of tokens in the input
enum class TokenType {
    INTEGER,                // Integer literal
    IDENTIFIER,             // Identifier (variable or keyword)
    PLUS,                   // Addition operator
    MINUS,                  // Subtraction operator
    MULTIPLY,               // Multiplication operator
    DIVIDE,                 // Division operator
    MODULUS,                // Modulus operator
    EQUAL,                  // Equal to operator
    NOT_EQUAL,              // Not equal to operator
    LESS_THAN,              // Less than operator
    LESS_THAN_OR_EQUAL,     // Less than or equal to operator
    GREATER_THAN,           // Greater than operator
    GREATER_THAN_OR_EQUAL,  // Greater than or equal to operator
    LPARENT,                 // Left parenthesis
    RPARENT,                 // Right parenthesis
    END_OF_INPUT            // End of input
};


// Structure representing a token with a type and a value
struct Token {
    TokenType type;
    std::string value;
};


// Lexer class responsible for tokenizing the input string
class Lexer {
public:
	
	// Constructor takes an input string
    Lexer(const std::string& input) : input_(input), position_(0) {}

	// Method to get the next token from the input string
    Token getNextToken() {
    	
        while (position_ < input_.size()) {
            char currentChar = input_[position_++];

			// Check if the character is a digit to tokenize an integer
            if (std::isdigit(currentChar)) {
                std::string value;
                value += currentChar;
                while (position_ < input_.size() && std::isdigit(input_[position_])) {
                    value += input_[position_++];
                }
                return {TokenType::INTEGER, value};
            } 
			
			// Check if the character is an alphabet letter or underscore to tokenize an identifier
			else if (std::isalpha(currentChar) || currentChar == '_') {
                std::string value;
                value += currentChar;
                while (position_ < input_.size() && (std::isalnum(input_[position_]) || input_[position_] == '_')) {
                    value += input_[position_++];
                }
                
                // Check if the identifier is a keyword
                return isKeyword(value) ? Token{TokenType::IDENTIFIER, value} : Token{TokenType::IDENTIFIER, value};
            } 
            
			// Check for arithmetic operators
			else if (currentChar == '+') {
                return {TokenType::PLUS, "+"};
            } 
            
			else if (currentChar == '-') {
                return {TokenType::MINUS, "-"};
            } 
            
			else if (currentChar == '*') {
                return {TokenType::MULTIPLY, "*"};
            } 
			
			else if (currentChar == '/') {
                return {TokenType::DIVIDE, "/"};
            }
            
            // Check for the modulus operator
	        else if (currentChar == '%') {
	            return {TokenType::MODULUS, "%"};
	        }
            
			// Check for parentheses
			else if (currentChar == '(') {
    			return {TokenType::LPARENT, "("};
			} 
			
			else if (currentChar == ')') {
    			return {TokenType::RPARENT, ")"};
            } 
			
			// Ignore whitespace
			else if (std::isspace(currentChar)) {
            
                // Ignore whitespace
                continue;
            } 
			
			else {
                // Handle invalid characters
                std::cout << "Syntax error at position " << position_ << ": Unexpected token - Type: " 
				<< static_cast<int>(currentChar) << ", Value: " << currentChar << std::endl;
                return {TokenType::END_OF_INPUT, ""};
            }
        }
        
        return {TokenType::END_OF_INPUT, ""};
    }
	
	// Method to unget the last token
    void ungetToken(const Token& token) {
        if (token.type != TokenType::END_OF_INPUT) {
            position_ -= token.value.length();
        }
    }

	// Method to get the current position in the input string
    size_t getPosition() const {
        return position_;
    }

private:
    std::string input_;
    size_t position_;
    
    // Map to store keywords and their corresponding token types
    std::unordered_map<std::string, TokenType> keywords_ = {
        {"if", TokenType::IDENTIFIER},
        {"else", TokenType::IDENTIFIER},
        {"while", TokenType::IDENTIFIER},
        {"do", TokenType::IDENTIFIER},
        {"break", TokenType::IDENTIFIER},
        {"continue", TokenType::IDENTIFIER},
        {"int", TokenType::IDENTIFIER},
        {"double", TokenType::IDENTIFIER},
        {"float", TokenType::IDENTIFIER},
        {"return", TokenType::IDENTIFIER},
        {"char", TokenType::IDENTIFIER},
        {"case", TokenType::IDENTIFIER},
        {"long", TokenType::IDENTIFIER},
        {"short", TokenType::IDENTIFIER},
        {"typedef", TokenType::IDENTIFIER},
        {"switch", TokenType::IDENTIFIER},
        {"unsigned", TokenType::IDENTIFIER},
        {"void", TokenType::IDENTIFIER},
        {"static", TokenType::IDENTIFIER},
        {"struct", TokenType::IDENTIFIER},
        {"sizeof", TokenType::IDENTIFIER},
        {"volatile", TokenType::IDENTIFIER},
        {"enum", TokenType::IDENTIFIER},
        {"const", TokenType::IDENTIFIER},
        {"union", TokenType::IDENTIFIER},
        {"extern", TokenType::IDENTIFIER},
        {"bool", TokenType::IDENTIFIER},
        
    };

	// Method to check if a given value is a keyword
    bool isKeyword(const std::string& value) {
        return keywords_.find(value) != keywords_.end();
    }
};


// AST (Abstract Syntax Tree) Node base class
class ASTNode {
public:
    virtual ~ASTNode() = default;
    virtual std::unique_ptr<ASTNode> clone() const = 0;
};


// Binary operator node in the AST
class BinaryOpNode : public ASTNode {
public:
	
	// Constructor takes the operation type and two operands
    BinaryOpNode(TokenType op, std::unique_ptr<ASTNode> left, std::unique_ptr<ASTNode> right)
        : op_(op), left_(std::move(left)), right_(std::move(right)) {}

	// Method to get the operation type
    TokenType getOperation() const {
        return op_;
    }

	// Method to get the left operand
    const ASTNode* getLeft() const {
        return left_.get();
    }

	// Method to get the right operand
    const ASTNode* getRight() const {
        return right_.get();
    }
    
    // Method to clone the current node
    std::unique_ptr<ASTNode> clone() const override {
        return std::make_unique<BinaryOpNode>(op_, left_->clone(), right_->clone());
    }

private:
    TokenType op_;
    std::unique_ptr<ASTNode> left_;
    std::unique_ptr<ASTNode> right_;
};

// Integer node in the AST
class IntegerNode : public ASTNode {
public:
	
	// Constructor takes the integer value
    IntegerNode(int value) : value_(value) {}

	// Method to get the integer value
    int getValue() const {
        return value_;
    }
    
    // Method to clone the current node
    std::unique_ptr<ASTNode> clone() const override {
        return std::make_unique<IntegerNode>(value_);
    }

private:
    int value_;
};

// Identifier node in the AST
class IdentifierNode : public ASTNode {
public:
	
	// Constructor takes the identifier name
    IdentifierNode(const std::string& name) : name_(name) {}

	// Method to get the identifier name
    std::string getName() const {
        return name_;
    }
	
	// Method to clone the current node
    std::unique_ptr<ASTNode> clone() const override {
        return std::make_unique<IdentifierNode>(name_);
    }

private:
    std::string name_;
};

// Parser class responsible for constructing the AST from the token stream
class Parser {
public:
	
	// Constructor takes a lexer
    Parser(Lexer& lexer) : lexer_(lexer) {}
	
	// Method to parse an expression
    std::unique_ptr<ASTNode> parseExpression() {
        return parseAddSub();
    }

private:
    Lexer& lexer_;

	// Method to parse addition and subtraction
    std::unique_ptr<ASTNode> parseAddSub() {
        auto left = parseMulDiv();
        while (true) {
            Token token = lexer_.getNextToken();
            if (token.type == TokenType::PLUS || token.type == TokenType::MINUS) {
                auto right = parseMulDiv();
                left = std::make_unique<BinaryOpNode>(token.type, std::move(left), std::move(right));
            } else {
                lexer_.ungetToken(token);
                break;
            }
        }
        return left;
    }

	// Method to parse multiplication and division
    std::unique_ptr<ASTNode> parseMulDiv() {
        auto left = parseFactor();
        while (true) {
            Token token = lexer_.getNextToken();
            if (token.type == TokenType::MULTIPLY || token.type == TokenType::DIVIDE || token.type == TokenType::MODULUS) {
                auto right = parseFactor();
                left = std::make_unique<BinaryOpNode>(token.type, std::move(left), std::move(right));
            } else {
                lexer_.ungetToken(token);
                break;
            }
        }
        return left;
    }

	// Method to parse a factor
    std::unique_ptr<ASTNode> parseFactor() {
        Token token = lexer_.getNextToken();

        if (token.type == TokenType::INTEGER || token.type == TokenType::IDENTIFIER) {
            if (token.type == TokenType::INTEGER) {
                return std::make_unique<IntegerNode>(std::stoi(token.value));
            } else {
                return std::make_unique<IdentifierNode>(token.value);
            }
        } else if (token.type == TokenType::LPARENT) {
            auto expr = parseExpression();
            token = lexer_.getNextToken();
            if (token.type != TokenType::RPARENT) {
                std::cerr << "Syntax error: Expected ')'" << std::endl;
                throw std::runtime_error("Syntax error");
            }
            return expr;
        } else {
            std::cerr << "Syntax error at position " << lexer_.getPosition() << ": Unexpected token - Type: " 
                << static_cast<int>(token.type) << ", Value: " << token.value << std::endl;
            throw std::runtime_error("Syntax error");
        }
    }
};

// Function to print AST nodes recursively
void printAST(const std::unique_ptr<ASTNode>& node, int indent = 0) {
    if (node) {
        if (const IntegerNode* intNode = dynamic_cast<const IntegerNode*>(node.get())) {
            std::cout << std::string(indent, ' ') << "Integer: " << intNode->getValue() << std::endl;
        } 
		
		else if (const IdentifierNode* idNode = dynamic_cast<const IdentifierNode*>(node.get())) {
            std::cout << std::string(indent, ' ') << "Identifier: " << idNode->getName() << std::endl;
        } 
		
		else if (const BinaryOpNode* opNode = dynamic_cast<const BinaryOpNode*>(node.get())) {
            std::cout << std::string(indent, ' ') << "Operator: ";

            switch (opNode->getOperation()) {
			    case TokenType::PLUS:
			        std::cout << "+" << std::endl;
			        break;
			
			    case TokenType::MINUS:
			        std::cout << "-" << std::endl;
			        break;
			
			    case TokenType::MULTIPLY:
			        std::cout << "*" << std::endl;
			        break;
			
			    case TokenType::DIVIDE:
			        std::cout << "/" << std::endl;
			        break;
			
			    case TokenType::MODULUS: 
			        std::cout << "%" << std::endl;
			        break;
			
			    case TokenType::EQUAL:
			        std::cout << "==" << std::endl;
			        break;
			
			    case TokenType::NOT_EQUAL:
			        std::cout << "!=" << std::endl;
			        break;
			
			    case TokenType::LESS_THAN:
			        std::cout << "<" << std::endl;
			        break;
			
			    case TokenType::LESS_THAN_OR_EQUAL:
			        std::cout << "<=" << std::endl;
			        break;
			
			    case TokenType::GREATER_THAN:
			        std::cout << ">" << std::endl;
			        break;
			
			    case TokenType::GREATER_THAN_OR_EQUAL:
			        std::cout << ">=" << std::endl;
			        break;
			
			}

            
            printAST(opNode->getLeft()->clone(), indent + 2);
            printAST(opNode->getRight()->clone(), indent + 2);
        }
    }
}

// Function to modify the input expression
std::string modifyExpression(const std::string& input) {
    std::string modified;
    for (char ch : input) {
        if (ch == '+' || ch == '-' || ch == '*' || ch == '/' || ch == '(' || ch == ')') {
            modified += ' ';
            modified += ch;
            modified += ' ';
        } else {
            modified += ch;
        }
    }
    return modified;
}

// Main function
int main() {
    const int MAX_SIZE = 100;
    char c[MAX_SIZE];
    char choice;

    do {
        cout << "\nEnter your code (up to " << MAX_SIZE - 1 << " characters):\n";
        cout << "\n";
        cin.getline(c, MAX_SIZE);

        // Modify the input to add spaces around operators and parentheses
        std::string modifiedInput = modifyExpression(c);

        // Lexical Analysis (Parser)
        parse(const_cast<char*>(modifiedInput.c_str()));

        // Syntax Analysis
        
        // Print the parsed AST
        cout << "\nParsed AST:\n";
        
        // Create a lexer with the modified input string
        Lexer lexer(modifiedInput);
        
        // Create a parser with the lexer
        Parser parser(lexer);

        try {
        	
        	// Parse the expression and get the AST
            std::unique_ptr<ASTNode> ast = parser.parseExpression();
            printAST(ast);
        } catch (const std::exception& e) {
            cerr << "Error: " << e.what() << endl;
        }

        cout << "\nDo you want to continue? (y/n): ";
        cout << "\n";
        cin >> choice;
        cin.ignore();  // Clear the newline character from the buffer

    } while (choice == 'y' || choice == 'Y');

    return 0;
}


