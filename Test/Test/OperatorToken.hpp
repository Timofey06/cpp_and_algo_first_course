#pragma once
#include <string>

#include "AbstractToken.hpp"
#include "OperandToken.hpp"

template <typename T, bool IsBinaryBool>
class OperatorToken : public AbstractToken {
 public:
  OperatorToken(const std::string& token) : AbstractToken(token) {}
  bool IsBinary() const { return IsBinaryBool; }
  virtual void Calculate(OperandToken<T>* lhs, OperandToken<T>* rhs) const {
    // static_assert(!IsBinaryBool);
    lhs->SetNewValue(0);
    rhs->SetNewValue(0);
  }
  virtual void Calculate(OperandToken<T>* operand) const {
    // static_assert(IsBinaryBool);
    operand->SetNewValue(0);
  }
};