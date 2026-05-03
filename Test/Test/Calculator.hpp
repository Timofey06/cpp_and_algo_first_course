#pragma once
#include <stack>
#include <string>
#include <vector>

#include "AbstractToken.hpp"
#include "BracketToken.hpp"
#include "ExprInPolishNotation.hpp"
#include "OperandToken.hpp"
#include "OperatorToken.hpp"

template <typename T>
class Calculator {
 public:
  static T CalculateExpr(const std::string& expr) {
    std::vector<AbstractToken*> polish_notation(
        ExprInPolishNotation<T>(expr).GetTokens());
    std::stack<AbstractToken*> tokens_line;
    size_t notation_lenght = polish_notation.size();
    for (size_t i = 0; i < notation_lenght; i++) {
      tokens_line.push(polish_notation[i]);
    }
    AbstractToken* last_operator = tokens_line.top();
    tokens_line.pop();
    CalculateOperationInLine(last_operator, tokens_line);
    T ans = reinterpret_cast<OperandToken<T>*>(tokens_line.top())->GetValue();
    for (size_t i = 0; i < polish_notation.size(); i++) {
      delete polish_notation[i];
    }
    return ans;
  }

 private:
  static void CalculateOperationInLine(
      AbstractToken* current_token, std::stack<AbstractToken*>& tokens_line) {
    if (ExprInPolishNotation<T>::IsBinarOperator(current_token)) {
      // So we get the first operand
      AbstractToken* first = tokens_line.top();
      tokens_line.pop();
      CalculateOperationInLine(first, tokens_line);
      AbstractToken* fir = tokens_line.top();
      tokens_line.pop();

      // So we get the second operand
      AbstractToken* second = tokens_line.top();
      tokens_line.pop();
      CalculateOperationInLine(second, tokens_line);
      AbstractToken* sec = tokens_line.top();
      tokens_line.pop();

      // Apply the operation and return the result to the stack
      (reinterpret_cast<OperatorToken<T, true>*>(current_token))
          ->Calculate(reinterpret_cast<OperandToken<T>*>(fir),
                      reinterpret_cast<OperandToken<T>*>(sec));
      tokens_line.push(fir);
    } else if (ExprInPolishNotation<T>::IsUnarOperator(current_token)) {
      AbstractToken* first = tokens_line.top();
      tokens_line.pop();
      CalculateOperationInLine(first, tokens_line);
      (reinterpret_cast<OperatorToken<T, false>*>(current_token))
          ->Calculate(reinterpret_cast<OperandToken<T>*>(tokens_line.top()));
    } else {
      tokens_line.push(current_token);
    }
  }
};