#include <iostream>
#include <fstream>
#include <string>
#include <cctype>

using namespace std;

string identifyToken(const string &token) {
    string keywords[] = {"int","float","char","double","if","else","while","for","return","void"};
    for (int i = 0; i < 10; i++) {
        if (token == keywords[i])
            return "Keyword";
    }

    if ((isalpha(token[0]) || token[0] == '_')) {
        bool valid = true;
        for (size_t i = 1; i < token.size(); i++) {
            if (!isalnum(token[i]) && token[i] != '_') {
                valid = false;
                break;
            }
        }
        if (valid)
            return "Identifier";
    }

    bool isNum = true;
    for (size_t i = 0; i < token.size(); i++) {
        if (!isdigit(token[i]) && token[i] != '.') {
            isNum = false;
            break;
        }
    }
    if (isNum && !token.empty())
        return "Number";

    if (token.size() >= 2 && token[0] == '"' && token[token.size() - 1] == '"')
        return "String Literal";

    if (token.size() == 3 && token[0] == '\'' && token[token.size() - 1] == '\'')
        return "Character Literal";

    string ops[] = {"+","-","*","/","=","==","!=","<",">","<=",">=","&&","||"};
    for (int i = 0; i < 13; i++) {
        if (token == ops[i])
            return "Operator";
    }

    string symbols = ";,(){}[]";
    if (token.size() == 1 && symbols.find(token[0]) != string::npos)
        return "Special Symbol";

    return "Unknown / Invalid";
}

void processFileTokens(const string &filename) {
    ifstream inputFile(filename.c_str());
    ofstream resultFile("result.txt");

    if (!inputFile.is_open() || !resultFile.is_open())
        return;

    string token;
    while (inputFile >> token) {
        string type = identifyToken(token);
        resultFile << token << " → " << type << endl;
    }

    inputFile.close();
    resultFile.close();
}

int main() {
    processFileTokens("output.txt");
    return 0;
}
