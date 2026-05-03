#pragma once
#include <string>

#include "OperandToken.hpp"
#include "OperatorToken.hpp"

template <typename T>
class UnarMinusOperatorToken : public OperatorToken<T, false> {
 public:
  UnarMinusOperatorToken() : OperatorToken<T, false>("-") {}
  void Calculate(OperandToken<T>* operand) const override {
    operand->SetNewValue(-(operand->GetValue()));
  }
};