#include "INI_parser.h"

#include <catch2/catch_test_macros.hpp>

TEST_CASE("Positive tests", "[test1]") {
	IniParser parser("D:\\SL\\INI_parser\\positive_tests.txt");
	SECTION("Base scenario") {
		CHECK(parser.GetValue<int>("Section.var") == 1);
		
	}

	SECTION("Few Sections") {
		CHECK(parser.GetValue<int>("Section1.var1") == 1);
		CHECK(parser.GetValue<int>("Section1.var2") == 2);
		CHECK(parser.GetValue<int>("Section2.var2_1") == 3);
		CHECK(parser.GetValue<int>("Section2.var2_2") == 4);
			
	}

	SECTION("Different data types") {
		CHECK(parser.GetValue<std::string>("Section3.name") == "John Doe");
		CHECK(parser.GetValue<int>("Section3.port") == 8080);
		CHECK(parser.GetValue<double>("Section3.pi") == 3.14);
		CHECK(parser.GetValue<float>("Section3.pi_again") == 3.14f);
		CHECK(parser.GetValue<bool>("Section3.enabled") == true);
	}

	SECTION("Empty value") {
		CHECK(parser.GetValue<std::string>("Section4.empty") == "");
	}
	
	SECTION("Comments") {
		CHECK(parser.GetValue<std::string>("Section5.name") == "John");
	}

}

TEST_CASE("Negative tests", "[test2]") {
	IniParser parser("D:\\SL\\INI_parser\\negative_tests.txt");
	SECTION("Wrong file path") {
		CHECK_THROWS_AS(IniParser("wrong_path.txt"), std::runtime_error);
	}
	
	SECTION("Nonexisting section") {
		CHECK_THROWS_AS(parser.GetValue<int>("ImagineSection.var"), SectionNotFound);
	}

	SECTION("Nonexisting variable") {
		CHECK_THROWS_AS(parser.GetValue<int>("ExistingSection.nonexisting"), ValueNotFound);
	}

	
	SECTION("Nonexisting variable name") {
		CHECK_THROWS_AS(parser.GetValue<int>("Section.var"), SyntaxException);
	}

	SECTION("Wrong path format") {
		CHECK_THROWS_AS(parser.GetValue<int>("Section3"), std::runtime_error);
	}

}
