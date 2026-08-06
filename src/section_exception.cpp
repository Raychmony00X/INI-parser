#include "section_exception.h"

SectionNotFound::SectionNotFound(const std::string& name_section) {
	m_name_section = name_section;
	m_message = "Section " + m_name_section + " not found";
}

const char* SectionNotFound::what() const noexcept {
	const char* message = m_message.c_str();
	return message;
}