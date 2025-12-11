#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX 200

char opStack[MAX];
int top = -1;

int valStack[MAX];
int valTop = -1;

// Operator Stack
void push(char ch) {
    opStack[++top] = ch;
}
char pop() {
    return opStack[top--];
}

// Value Stack
void pushVal(int val) {
    valStack[++valTop] = val;
}
int popVal() {
    return valStack[valTop--];
}

// Power function (no math.h used)
int power(int base, int exp) {
    int result = 1;
    for (int i = 0; i < exp; i++)
        result *= base;
    return result;
}

// Operator precedence
int priority(char ch) {
    if (ch == '+' || ch == '-') return 1;
    if (ch == '*' || ch == '/') return 2;
    if (ch == '^') return 3;
    return 0;
}

// Infix to Postfix Conversion
void infixToPostfix(char infix[], char postfix[]) {
    int i = 0, k = 0;
    char x;

    while (infix[i] != '\0') {

        if (infix[i] == ' ') {
            i++;
            continue;
        }

        // If number (multi-digit)
        if (isdigit(infix[i])) {
            while (isdigit(infix[i])) {
                postfix[k++] = infix[i++];
            }
            postfix[k++] = ' ';
        }

        // If '('
        else if (infix[i] == '(') {
            push(infix[i]);
            i++;
        }

        // If ')'
        else if (infix[i] == ')') {
            while ((x = pop()) != '(') {
                postfix[k++] = x;
                postfix[k++] = ' ';
            }
            i++;
        }

        // If operator
        else {
            while (top != -1 &&
      (priority(opStack[top]) > priority(infix[i]) ||
      (priority(opStack[top]) == priority(infix[i]) && infix[i] != '^')))
 {
                postfix[k++] = pop();
                postfix[k++] = ' ';
            }
            push(infix[i]);
            i++;
        }
    }

    while (top != -1) {
        postfix[k++] = pop();
        postfix[k++] = ' ';
    }

    postfix[k] = '\0';
}

// Postfix Evaluation
int evaluatePostfix(char postfix[]) {
    int i = 0, num, a, b;

    while (postfix[i] != '\0') {

        if (postfix[i] == ' ') {
            i++;
            continue;
        }

        if (isdigit(postfix[i])) {
            num = 0;
            while (isdigit(postfix[i])) {
                num = num * 10 + (postfix[i] - '0');
                i++;
            }
            pushVal(num);
        }

        else {
            b = popVal();
            a = popVal();

            if (postfix[i] == '+') pushVal(a + b);
            else if (postfix[i] == '-') pushVal(a - b);
            else if (postfix[i] == '*') pushVal(a * b);
            else if (postfix[i] == '/') pushVal(a / b);
            else if (postfix[i] == '^') pushVal(power(a, b));

            i++;
        }
    }

    return popVal();
}

// MAIN with Repeat Execution
int main() {
    char infix[MAX], postfix[MAX];
    char choice;

    do {
        top = -1;
        valTop = -1;

        printf("\nEnter Infix Expression: ");
        fgets(infix, MAX, stdin);
        infix[strcspn(infix, "\n")] = '\0';   // remove newline

        infixToPostfix(infix, postfix);

        printf("Postfix Expression: %s\n", postfix);
        printf("Result: %d\n", evaluatePostfix(postfix));

        printf("\nDo you want to calculate again? (y/n): ");
        scanf(" %c", &choice);
        getchar();  // clear input buffer

    } while (choice == 'y' || choice == 'Y');

    printf("\nProgram Ended.\n");
    return 0;
}









