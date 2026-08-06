#include "INI_parser.h"
#include "section_exception.h"
#include "value_exception.h"
#include "syntax_exception.h"

#include <string>
#include <type_traits>

void IniParser::LineParseSection(const std::string& line) {
	if (line.find_first_not_of(" \t") == std::string::npos) return;
	
	size_t comment_pos = line.find(';');
	if (comment_pos != std::string::npos) {
		size_t first_char = line.find_first_not_of(" \t");
		if (first_char == comment_pos) {
			return;  
		}

	}

	size_t left = line.find('[');
	size_t right = line.find(']');
	if (left != std::string::npos && right != std::string::npos) {
		if (!(left < right)) {
			throw SyntaxException("'[' must be before ']'", m_line_number);
		}

		size_t start = left + 1;
		size_t length = right - left - 1;
		std::string section = line.substr(start, length);

		size_t triming_start = section.find_first_not_of(" \t");
		size_t triming_end = section.find_last_not_of(" \t");
		section = section.substr(triming_start, triming_end - triming_start + 1);
		
		if (!section.empty()) {
			m_current_section = section;
		} else {
			throw SyntaxException("section is empty", m_line_number);
		}

	}

}

void IniParser::LineParseExpression(const std::string& line) {
	std::string expression;
	size_t comment = line.find(';');
	if (comment != std::string::npos) {
		expression = line.substr(0, comment);
	}
	else {
		expression = line;
	}

	size_t i = expression.find('=');
	if (i != std::string::npos) {
		std::string left = expression.substr(0, i);
		std::string right = expression.substr(i + 1);

		size_t triming_start_left = left.find_first_not_of(" \t");
		size_t triming_end_left = left.find_last_not_of(" \t");
		std::string new_left = left.substr(triming_start_left, triming_end_left -
			triming_start_left + 1);

		size_t triming_start_right = right.find_first_not_of(" \t");
		size_t triming_end_right = right.find_last_not_of(" \t");
		std::string new_right;
		if (triming_start_right != std::string::npos && triming_end_right != std::string::npos) {
			new_right = right.substr(triming_start_right, triming_end_right - triming_start_right + 1);
		} else {
			new_right = "";
		}

		if (m_current_section.empty()) {
			throw SyntaxException("section is empty", m_line_number);
		}

		if (!new_left.empty()) { 
			m_data[m_current_section][new_left] = new_right;
		} else {
			throw SyntaxException("variable is empty", m_line_number);
		}

	} else {
		throw SyntaxException("Syntax error: expression must have '='", 
			m_line_number);
	}

}

int IniParser::ConvertToInt(const std::string& str) const {
	int i = std::stoi(str);
	return i;
}

double IniParser::ConvertToDouble(const std::string& str) const {
	double d = std::stod(str);
	return d;
}

float IniParser::ConvertToFloat(const std::string& str) const {
	float f = std::stof(str);
	return f;
}

bool IniParser::ConvertToBool(const std::string& str) const {
	if (str == "true" || str == "1") return true;
	if (str == "false" || str == "0")return false;
	return 0;
}

IniParser::IniParser(const std::string& file_name) : m_file_name(file_name) {
	m_line_number = 0;

	std::ifstream file(m_file_name);
	if (!file.is_open()) {
		throw std::runtime_error("File doesn't open: " + m_file_name);
	}

	std::string line;
	while (std::getline(file, line)) {
		m_line_number++;
		if (line.find_first_not_of(" \t") == std::string::npos) continue;
		
		size_t first_char = line.find_first_not_of(" \t");
		if (first_char != std::string::npos && line[first_char] == ';') continue;
        if (line.find('[') != std::string::npos) {
			LineParseSection(line);
		} else {
			LineParseExpression(line);
		}

	}

}