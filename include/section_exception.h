#pragma once

#include <iostream>
#include <exception>

class SectionNotFound : public std::exception {
public:
	SectionNotFound(const std::string& name_section);

	const char* what() const noexcept;

private:
	std::string m_message;
	std::string m_name_section;
};