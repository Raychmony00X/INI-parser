#include "value_exception.h"

ValueNotFound::ValueNotFound(const std::string& section,const std::string& 
	variable, const std::vector<std::string>& variables) {
	m_section_name = section;
	m_variable_name = variable;
	m_available_variables = variables;
	m_message = "Variable " + m_variable_name + " not found in section " +
		m_section_name;
	if (!m_available_variables.empty()) {
		std::string str;
		for (size_t i = 0; i < m_available_variables.size(); ++i) {
			str += m_available_variables[i];
			if (i != m_available_variables.size() - 1) {
				str += ", ";
			}

		}

		m_message += ". Available variables: " + str;
	} else {
		m_message += ". No variables in this section";
	}

}

const char* ValueNotFound::what() const noexcept{
	const char* message = m_message.c_str();
	return message;
}