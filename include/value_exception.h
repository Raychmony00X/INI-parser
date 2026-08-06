#pragma once

#include <iostream>
#include <exception>
#include <vector>

class ValueNotFound : public std::exception {
public:
	ValueNotFound(const std::string& section,const std::string& variable, 
		const std::vector<std::string>& variables);

	const char* what() const noexcept;

private:
	std::string m_message;
	std::string m_section_name;
	std::string m_variable_name;
	std::vector<std::string> m_available_variables;
};