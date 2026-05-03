#pragma once
#include <string>

#include "AbstractToken.hpp"

class BracketToken : public AbstractToken {
 public:
  BracketToken(const std::string& token)
      : AbstractToken(token), is_open_("(" == token) {}
  bool IsOpening() const { return is_open_; }

 private:
  bool is_open_;
};