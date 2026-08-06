#pragma once

#include "section_exception.h"
#include "value_exception.h"
#include "syntax_exception.h"

#include <iostream>
#include<unordered_map>
#include <fstream>
#include <string>
#include <type_traits>
#include <vector>

class IniParser {
public:
	IniParser(const std::string& file_name);

	template<typename T>
	T GetValue(const std::string& path) const;

private:
	std::unordered_map < std::string, std::unordered_map<std::string, std::string>> m_data;
	std::string m_file_name;
	std::string m_current_section;
	int m_line_number;

	void LineParseSection(const std::string& line);

	void LineParseExpression(const std::string& line);

	int ConvertToInt(const std::string& str) const;

	double ConvertToDouble(const std::string& str) const;

	float ConvertToFloat(const std::string& str) const;

	bool ConvertToBool(const std::string& str) const;

	template<typename T>
	T Convert(const std::string& value) const;

};

template<typename T>
T IniParser::Convert(const std::string& value) const {
	if constexpr (std::is_same_v<T, int>) {
		return ConvertToInt(value);
	}
	else if constexpr (std::is_same_v<T, double>) {
		return ConvertToDouble(value);
	}
	else if constexpr (std::is_same_v<T, float>) {
		return ConvertToFloat(value);
	}
	else if constexpr (std::is_same_v<T, bool>) {
		return ConvertToBool(value);
	}
	else if constexpr (std::is_same_v<T, std::string>) {
		return value;
	}

}

template<typename T>
T IniParser::GetValue(const std::string& path) const {
	size_t point = path.find('.');
	if (point == std::string::npos) {
		throw std::runtime_error("Expression must have '.'");
	}

	std::string name_section = path.substr(0, point);
	std::string name_variable = path.substr(point + 1);

	auto it_section = m_data.find(name_section);
	if (it_section == m_data.end()) {
		throw SectionNotFound(name_section);
	}

	auto& section = it_section->second;
	auto it_variable = section.find(name_variable);
	if (it_variable == section.end()) {
		std::vector<std::string> available_vars;
		for (const auto& pair : section) {
			available_vars.push_back(pair.first);
		}

		throw ValueNotFound(name_section, name_variable, available_vars);
	}

	const auto& variable = it_variable->second;
	T result = this->template Convert<T>(variable);
	return result;
}