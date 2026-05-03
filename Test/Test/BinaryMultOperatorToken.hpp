#pragma once
#include <string>

#include "OperandToken.hpp"
#include "OperatorToken.hpp"

template <typename T>
class BinaryMultOperatorToken : public OperatorToken<T, true> {
 public:
  BinaryMultOperatorToken() : OperatorToken<T, true>("*") {}
  void Calculate(OperandToken<T>* lhs, OperandToken<T>* rhs) const override {
    lhs->SetNewValue(lhs->GetValue() * rhs->GetValue());
  }
};