#include <iostream>
#include <string>
using namespace std;

// stack last in fisrt out 
//stack is insid a class 
const int max_size=100;

class stack{

    int top;
    string item[max_size];

    public:
    stack():top(-1){}




    void push(string element)
    {
        if(top>= max_size-1)
        {
            cout<<"STACK IS FULL"<<endl;
        }
        else
        {
        top++;
        item[top]=element;
        }

    }





    bool is_empty()
    {
        return top<0;
    }




    string pop()
    {
        if(is_empty())
            cout<<"the stack is empty"<<endl;
        else{
        string element = item[top];
        top--;
        return element;
        }
    }




    string get_top()
    {
        string stacktop="";
        if(is_empty())
            cout<<"the stack is empty"<<endl;
        else{
            stacktop = item[top];   
        }

        return stacktop;
    }




    void display_stack()
    {
        if(is_empty())
        {
            cout<<"the stack is empty "<<endl;
        }
        else 
        {
            cout<<"[";
            for (int i = top; i >=0; i--)
            {
                cout<<item[i]<<" ";
            }
            cout<<"]";
            
        }
    }





    void test_simple_conversion() {
    stack op_stack;  
    string output = "";  
    // Let's manually convert: 3 + 6 * 2
    
    
    output += "3 ";  
    
    
    op_stack.push("+");
    
    output += "6 ";
    
    // Now we have '*', but according to weird rules, '+' has higher priority
    // So we need to pop the '+' first
    output += op_stack.pop() + " ";  // Pop the '+' and add to output
    
    op_stack.push("*");  // Now push the '*'
    
    output += "2 ";  // Last number
    
    // Pop any remaining operators
    while (!op_stack.is_empty()) {
        output += op_stack.pop() + " ";
    }
    
    cout << "Converted: " << output << endl;
    // Should print: "3 6 + 2 *"
}


    int get_priorety(string op)
    {

        if(op=="+" || op=="-") return 2;
        if(op=="*" || op=="/") return 1;
        return 0;


    }


    

    string convert_to_rpn(string expression) 
        {

    stack op_stack;
    string output = "";
    string token = "";
    
    cout << "\n=== Converting: " << expression << " ===" << endl;
    
    for (int i = 0; i < expression.length(); i++) {
        char c = expression[i];
        
        // Skip spaces
        if (c == ' ') continue;
        
        // If it's a digit or decimal point, build the number
        if (isdigit(c) || c == '.' || c == '-') {
            token += c;
        } 
        else 
        {
            // If we have built a number, add it to output
            if (!token.empty()) {
                output += token + " ";
                cout << "Added number: " << token << " -> output: '" << output << "'" << endl;
                token = "";
            }
            
            // Handle operators
            if (c == '+' || c == '-' || c == '*' || c == '/') {
                string current_op(1, c);  // Convert char to string
                
                // Check priority and pop operators from stack if needed
                while (!op_stack.is_empty() && 
                       get_priorety(op_stack.get_top()) >= get_priorety(current_op)) {
                    string popped_op = op_stack.pop();
                    output += popped_op + " ";
                    cout << "Popped operator: " << popped_op << " -> output: '" << output << "'" << endl;
                }
                
                op_stack.push(current_op);
                cout << "Pushed operator: " << current_op << " -> stack: ";
                op_stack.display_stack();
                cout << endl;
            }
        }
    }
    
    // Add the last token if there is one
    if (!token.empty()) {
        output += token + " ";
        cout << "Added final number: " << token << " -> output: '" << output << "'" << endl;
    }
    
    // Pop all remaining operators from stack
    while (!op_stack.is_empty()) {
        string popped_op = op_stack.pop();
        output += popped_op + " ";
        cout << "Popped remaining: " << popped_op << " -> output: '" << output << "'" << endl;
    }
    
    return output;
                                

}

    
};

int main()
{
    stack s;
    s.push("12");
    s.push("+");
    s.push("10");

    s.get_top();

    s.display_stack();
    s.test_simple_conversion();
}