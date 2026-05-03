#pragma once
#include <string>

#include "OperandToken.hpp"
#include "OperatorToken.hpp"

template <typename T>
class UnarPlusOperatorToken : public OperatorToken<T, false> {
 public:
  UnarPlusOperatorToken() : OperatorToken<T, false>("+") {}
  void Calculate(OperandToken<T>* operand) const override {
    operand->SetNewValue(+(operand->GetValue()));
  }
};