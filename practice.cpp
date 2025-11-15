#include <iostream>
#include <string>
using namespace std;

double simpleCalculator(string expression) {
    double result = 0.0;
    string token = "";
    char lastOperator = '+';
    
    // Add a space at the end to process the last token
    expression += " ";
    
    for (int i = 0; i < expression.length(); i++) 
    {
        char c = expression[i];
        
        if (c == ' ') 
        {
            // Process the completed token
            if (!token.empty()) 
            {
                double number = stod(token);
                
                if (lastOperator == '+') result += number;
                else if (lastOperator == '-') result -= number;
                else if (lastOperator == '*') result *= number;
                else if (lastOperator == '/') result /= number;
                
                token = "";
            }
            continue;
        }
        
        if (isdigit(c) || c == '.' || c == '-') 
        {
            token += c;
        } 
        
        else 
        {
            // If it's an operator, process current token and save operator
            if (!token.empty()) 
            {
                double number = stod(token);
                
                if (lastOperator == '+') result += number;
                else if (lastOperator == '-') result -= number;
                else if (lastOperator == '*') result *= number;
                else if (lastOperator == '/') result /= number;
                
                token = "";
            }
            lastOperator = c;
        }
    }
    
    return result;
}

int main() {
    string expr = "10 + 5 - 3 * 2";
    cout << expr << " = " << simpleCalculator(expr) << endl;
    return 0;
}