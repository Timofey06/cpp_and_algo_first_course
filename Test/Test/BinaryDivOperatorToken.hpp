#pragma once
#include <string>

#include "OperandToken.hpp"
#include "OperatorToken.hpp"

template <typename T>
class BinaryDivOperatorToken : public OperatorToken<T, true> {
 public:
  BinaryDivOperatorToken() : OperatorToken<T, true>("/") {}
  void Calculate(OperandToken<T>* lhs, OperandToken<T>* rhs) const override {
    lhs->SetNewValue(lhs->GetValue() / rhs->GetValue());
  }
};
