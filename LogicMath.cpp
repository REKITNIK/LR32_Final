#include "Stack.h"
#include "LogicMath.h"
#include <iostream>
#include <sstream>
#include <cctype>
#include <vector>

using namespace std;

// Функция для определения приоритета операторов
int getPriority(const string& op) {
    if (op == "!") return 3;  // отрицание - высший приоритет
    if (op == "&") return 2;  // логическое И
    if (op == "|" || op == "^") return 1;  // ИЛИ и XOR - низший приоритет
    return 0;  // для операндов
}

// Функция для применения оператора к операндам
string applyOperator(const string& op, const string& a, const string& b = "") {
    bool valA = (a == "1");
    bool valB = (b == "1");
    bool result;
    
    if (op == "!") {
        result = !valA;
    } else if (op == "&") {
        result = valA && valB;
    } else if (op == "|") {
        result = valA || valB;
    } else if (op == "^") {
        result = valA != valB;  // XOR
    } else {
        throw invalid_argument("Неизвестный оператор: " + op);
    }
    
    return result ? "1" : "0";
}

// Функция для преобразования выражения в обратную польскую запись (RPN)
string infixToRPN(const string& expression) {
    Stack operators;
    initializeStack(&operators);
    stringstream output;
    
    string token;
    stringstream ss(expression);
    
    while (ss >> token) {
        // Если токен - число (0 или 1)
        if (token == "0" || token == "1") {
            output << token << " ";
        }
        // Если токен - открывающая скобка
        else if (token == "(") {
            pushStack(&operators, token);
        }
        // Если токен - закрывающая скобка
        else if (token == ")") {
            while (!isStackEmpty(&operators) && peekStack(&operators) != "(") {
                output << popStack(&operators) << " ";
            }
            if (!isStackEmpty(&operators) && peekStack(&operators) == "(") {
                popStack(&operators);  // удаляем "("
            }
        }
        // Если токен - оператор
        else {
            while (!isStackEmpty(&operators) && 
                   getPriority(peekStack(&operators)) >= getPriority(token) &&
                   peekStack(&operators) != "(") {
                output << popStack(&operators) << " ";
            }
            pushStack(&operators, token);
        }
    }
    
    // Выталкиваем оставшиеся операторы из стека
    while (!isStackEmpty(&operators)) {
        output << popStack(&operators) << " ";
    }
    
    clearStack(&operators);
    return output.str();
}

// Функция для вычисления значения выражения в RPN
string evaluateRPN(const string& rpn) {
    Stack stack;
    initializeStack(&stack);
    
    stringstream ss(rpn);
    string token;
    
    while (ss >> token) {
        if (token == "0" || token == "1") {
            pushStack(&stack, token);
        } else {
            if (token == "!") {
                // Унарный оператор - нужен один операнд
                string operand = popStack(&stack);
                string result = applyOperator(token, operand);
                pushStack(&stack, result);
            } else {
                // Бинарный оператор - нужны два операнда
                string operand2 = popStack(&stack);
                string operand1 = popStack(&stack);
                string result = applyOperator(token, operand1, operand2);
                pushStack(&stack, result);
            }
        }
    }
    
    string finalResult = popStack(&stack);
    clearStack(&stack);
    return finalResult;
}

// Функция для предварительной обработки выражения
string preprocessExpression(const string& expression) {
    string result;
    
    for (size_t i = 0; i < expression.length(); i++) {
        char c = expression[i];
        
        // Пропускаем пробелы
        if (isspace(c)) continue;
        
        // Добавляем пробелы вокруг операторов и скобок для токенизации
        if (c == '(' || c == ')' || c == '!' || c == '&' || c == '|' || c == '^') {
            if (!result.empty() && result.back() != ' ') {
                result += ' ';
            }
            result += c;
            result += ' ';
        } else {
            result += c;
        }
    }
    
    return result;
}

// Основная функция для вычисления логического выражения
string evaluateLogicalExpression(const string& expression) {
    try {
        // Предварительная обработка выражения
        string processedExpr = preprocessExpression(expression);
        
        // Преобразование в обратную польскую запись
        string rpn = infixToRPN(processedExpr);
        
        // Вычисление значения
        return evaluateRPN(rpn);
    } catch (const exception& e) {
        cerr << "Ошибка при вычислении выражения: " << e.what() << endl;
        return "error";
    }
}

// Пример использования
int LogicMath() {
    // Тестовые примеры
    vector<string> testExpressions = {
        "0 & 1 | 1",
        "1 | 0 & 0",
        "!1 & 0",
        "1 ^ 0",
        "1 ^ 1",
        "(1 | 0) & 1",
        "!0 | 1 & 0"
    };
    
    cout << "Вычисление логических выражений:" << endl;
    cout << "=================================" << endl;
    
    for (const auto& expr : testExpressions) {
        string result = evaluateLogicalExpression(expr);
        cout << expr << " = " << result << endl;
    }
    
    // Интерактивный режим
    cout << "\nВведите логическое выражение (или 'quit' для выхода):" << endl;
    string input;
    
    while (true) {
        cout << "> ";
        getline(cin, input);
        
        if (input == "quit" || input == "exit") {
            break;
        }
        
        if (input.empty()) {
            continue;
        }
        
        string result = evaluateLogicalExpression(input);
        cout << "Результат: " << result << endl;
    }
    
    return 0;
}
