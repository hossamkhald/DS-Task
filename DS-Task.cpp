#include <iostream>
#include <string>
#include <cctype>
using namespace std;

class Node
{
public:
    char data;
    Node *next;

    Node(char value)
    {
        data = value;
        next = nullptr;
    }
};

class Stack
{
private:
    Node *top;

public:
    Stack()
    {
        top = nullptr;
    }

    bool isEmpty()
    {
        return top == nullptr;
    }

    void push(char value)
    {
        Node *newNode = new Node(value);

        newNode->next = top;
        top = newNode;
    }

    char pop()
    {
        if (isEmpty())
        {
            return '\0';
        }

        Node *temp = top;
        char value = temp->data;

        top = top->next;

        delete temp;

        return value;
    }

    char peek()
    {
        if (isEmpty())
        {
            return '\0';
        }

        return top->data;
    }

    ~Stack()
    {
        while (!isEmpty())
        {
            pop();
        }
    }

    int Priority(char c)
    {
        if (c == '-' || c == '+')
            return 1;
        else if (c == '*' || c == '/')
            return 2;
        else if (c == '^')
            return 3;
        else
            return 0;
    }

    string infix_to_postfix(string infix)
    {
        string postfix = "";

        for (int i = 0; i < infix.length(); i++)
        {
            if (infix[i] == ' ')
                continue;
            if (isalnum(infix[i]))
                postfix += infix[i];
            else if (infix[i] == '(')
                push('(');
            else if (infix[i] == ')')
            {
                while (!isEmpty() && peek() != '(')
                {
                    postfix += peek();
                    pop();
                }
                pop();
            }
            else
            {
                while (!isEmpty() && Priority(infix[i]) <= Priority(peek()))
                {
                    postfix += peek();
                    pop();
                }
                push(infix[i]);
            }
        }

        while (!isEmpty())
        {
            postfix += pop();
        }

        return postfix;
    }
};

int main()
{

    Stack s;

    string infix;

    cout << "Enter Infix Expression: ";
    getline(cin, infix);

    string postfix = s.infix_to_postfix(infix);

    cout << "Postfix Expression: " << postfix << endl;

    return 0;
}