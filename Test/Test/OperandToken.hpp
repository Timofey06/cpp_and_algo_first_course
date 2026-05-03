#pragma once
#include <charconv>
#include <string>

#include "AbstractToken.hpp"

template <typename T>
class OperandToken : public AbstractToken {
 public:
  OperandToken(const std::string& token) : AbstractToken(token) {
    std::from_chars(token.data(), token.data() + token.size(), value_);
  }
  OperandToken(const T& value)
      : AbstractToken(std::to_string(value)), value_(value) {}
  const T& GetValue() const { return value_; }
  void SetNewValue(const T& value) {
    value_ = value;
    string_token_ = std::to_string(value);
  }

 private:
  T value_;
};