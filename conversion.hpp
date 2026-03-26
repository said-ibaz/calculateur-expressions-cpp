#ifndef CONVERSION_HPP
#define CONVERSION_HPP

#include <string>

std::string infixeVersSuffixe(const std::string& expr);
void decouperExpression(const std::string& expr, std::string* T, int& N);

#endif
