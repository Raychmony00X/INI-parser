#include "syntax_exception.h"

#include <string>

SyntaxException::SyntaxException(const std::string& message, int line_number) {
	m_line_number = line_number;
	m_message = "Syntax error at line " + std::to_string(m_line_number) +": " + message;
}

const char* SyntaxException::what() const noexcept {
	const char* message = m_message.c_str();
	return message;
}