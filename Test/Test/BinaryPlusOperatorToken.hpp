#pragma once
#include <string>

#include "OperandToken.hpp"
#include "OperatorToken.hpp"

template <typename T>
class BinaryPlusOperatorToken : public OperatorToken<T, true> {
 public:
  BinaryPlusOperatorToken() : OperatorToken<T, true>("+") {}
  void Calculate(OperandToken<T>* lhs, OperandToken<T>* rhs) const override {
    lhs->SetNewValue(lhs->GetValue() + rhs->GetValue());
  }
};
