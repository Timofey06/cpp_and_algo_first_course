#pragma once
#include <stack>
#include <string>
#include <vector>

#include "AbstractToken.hpp"
#include "BinaryDivOperatorToken.hpp"
#include "BinaryMinusOperatorToken.hpp"
#include "BinaryMultOperatorToken.hpp"
#include "BinaryPlusOperatorToken.hpp"
#include "BracketToken.hpp"
#include "InvalidExpressionExeption.hpp"
#include "OperandToken.hpp"
#include "OperatorToken.hpp"
#include "UnarMinusOperatorToken.hpp"
#include "UnarPlusOperatorToken.hpp"

template <typename T>
class ExprInPolishNotation {
 public:
  ExprInPolishNotation(const std::string& expr) {
    ExprToPolishNotation(ExprToTokenNotation(expr));
  }
  const std::vector<AbstractToken*>& GetTokens() { return tokens_; }
  static bool IsOperand(AbstractToken* token) {
    return dynamic_cast<OperandToken<T>*>(token);
  }
  static bool IsUnarOperator(AbstractToken* token) {
    return dynamic_cast<OperatorToken<T, false>*>(token);
  }
  static bool IsBinarOperator(AbstractToken* token) {
    return dynamic_cast<OperatorToken<T, true>*>(token);
  }
  static bool IsBracket(AbstractToken* token) {
    return dynamic_cast<BracketToken*>(token);
  }
  static size_t GetPriority(AbstractToken* token) {
    std::string str_token = token->GetStringToken();
    if ((str_token == "+" || str_token == "-") && IsUnarOperator(token)) {
      return kMagicThree;
    }
    if (str_token == "+" || str_token == "-") {
      return 1;
    }
    if (str_token == ")") {
      return 0;
    }
    return 2;
  }

 private:
  void ExprToPolishNotation(const std::vector<AbstractToken*>& tokens) {
    std::stack<AbstractToken*> output;
    for (auto it = tokens.rbegin(); it != tokens.rend(); ++it) {
      if (IsOperand(*it)) {
        tokens_.push_back(*it);
      } else if (IsBracket(*it)) {
        WorkWithBrackets(output, *it);
      } else {
        while (!output.empty() &&
               GetPriority(*it) <= GetPriority(output.top())) {
          tokens_.push_back(output.top());
          output.pop();
        }
        output.push(*it);
      }
    }
    while (!output.empty()) {
      if (output.top()->GetStringToken() == "(" ||
          output.top()->GetStringToken() == ")") {
        throw InvalidExpr();
      }
      tokens_.push_back(output.top());
      output.pop();
    }
  }

  void WorkWithBrackets(std::stack<AbstractToken*>& output, AbstractToken* it) {
    if (it->GetStringToken() == ")") {
      output.push(it);
    } else {
      delete it;
      while (!output.empty() && output.top()->GetStringToken() != ")") {
        if (output.top()->GetStringToken() == "(") {
          throw InvalidExpr();
        }
        tokens_.push_back(output.top());
        output.pop();
      }
      if (output.empty()) {
        throw InvalidExpr();
      }
      delete output.top();
      output.pop();
    }
  }

  void WorkWithOperator(char let, std::vector<AbstractToken*>& tokens_vector) {
    if (tokens_vector.empty()) {
      throw InvalidExpr();
    }
    bool is_binary = (IsBinarOperator(tokens_vector.back()) ||
                      tokens_vector.back()->GetStringToken() == "(");
    if (!is_binary) {
      AbstractToken* token = CreateBinaryOperator(let);
      tokens_vector.push_back(token);
    } else {
      AbstractToken* token = CreateUnarOperator(let);
      tokens_vector.push_back(token);
    }
  }

  AbstractToken* CreateBinaryOperator(char let) {
    if (let == '+') {
      return new BinaryPlusOperatorToken<T>();
    }
    if (let == '-') {
      return new BinaryMinusOperatorToken<T>();
    }
    if (let == '*') {
      return new BinaryMultOperatorToken<T>();
    }
    return new BinaryDivOperatorToken<T>();
  }

  AbstractToken* CreateUnarOperator(char let) {
    if (let == '+') {
      return new UnarPlusOperatorToken<T>();
    }
    return new UnarMinusOperatorToken<T>();
  }

  void AddBracket(char let, std::vector<AbstractToken*>& tokens_vector) {
    AbstractToken* token = new BracketToken(std::string(1, let));
    if (let == '(' && !tokens_vector.empty()) {
      if (tokens_vector.back()->GetStringToken() == ")") {
        throw InvalidExpr();
      }
    }
    tokens_vector.push_back(token);
  }

  std::vector<AbstractToken*> ExprToTokenNotation(const std::string& expr) {
    std::vector<AbstractToken*> tokens_vector;
    std::string current_operand;
    for (char let : expr) {
      if (let == ' ') {
        continue;
      }
      if (kValuesChar.find(let) < kValuesChar.length()) {
        current_operand += let;
      } else {
        if (!current_operand.empty()) {
          AbstractToken* token = new OperandToken<T>(current_operand);
          tokens_vector.push_back(token);
          current_operand.clear();
        }
        if (kOperatorChar.find(let) < kOperatorChar.length()) {
          WorkWithOperator(let, tokens_vector);
        } else {
          AddBracket(let, tokens_vector);
        }
      }
    }
    if (!current_operand.empty()) {
      AbstractToken* token = new OperandToken<T>(current_operand);
      tokens_vector.push_back(token);
    }
    return tokens_vector;
  }

  std::vector<AbstractToken*> tokens_;
  const std::string kValuesChar = "0123456789.";
  const std::string kOperatorChar = "+-*/";
  static const size_t kMagicThree = 3;
};