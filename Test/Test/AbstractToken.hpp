#pragma once
#include <string>

class AbstractToken {
 public:
  AbstractToken(const std::string& token) : string_token_(token) {}
  const std::string& GetStringToken() const { return string_token_; }
  virtual ~AbstractToken() {}

 protected:
  std::string string_token_;
};