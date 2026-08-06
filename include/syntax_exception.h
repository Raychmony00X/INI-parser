#pragma once

#include <exception>
#include <string>

class SyntaxException : public std::exception {
public:
	SyntaxException(const std::string& message, int line_number);

	const char* what() const noexcept;

private:
	std::string m_message;
	int m_line_number;
};