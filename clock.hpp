#include <vector>
#include <string>
#include <iostream>
#include <array>
#include <thread>
#include <chrono>

#ifndef CLOCK_HPP
#define CLOCK_HPP

using namespace std;

class Clock {
	inline string line(int, int, size_t);
	inline array<int, 3> convert(int);
	const string gap = "   ";
	const vector<string> colon {{"     "},
						  {"  *  "},
						  {"     "},
						  {"  *  "},
						  {"     "}};
	const vector<vector<string>> nums   {{{" 0000 "},
									{"00  00"},
									{"00  00"},
									{"00  00"},
									{" 0000 "}},
								   {{"1111  "},
									{"  11  "},
									{"  11  "},
									{"  11  "},
									{"111111"}},
								   {{" 2222 "},
									{"22  22"},
									{"   22 "},
									{"  22  "},
									{"222222"}},
								   {{" 3333 "},
									{"33  33"},
									{"   333"},
									{"33  33"},
									{" 3333 "}},
								   {{"44  44"},
									{"44  44"},
									{"444444"},
									{"    44"},
									{"    44"}},
								   {{"555555"},
									{"55    "},
									{"55555 "},
									{"    55"},
									{"55555 "}},
								   {{" 6666 "},
									{"66    "},
									{"66666 "},
									{"66  66"},
									{" 6666 "}},
								   {{"777777"},
									{"   77 "},
									{"  77  "},
									{" 77   "},
									{"77    "}},
								   {{" 8888 "},
									{"88  88"},
									{" 8888 "},
									{"88  88"},
									{" 8888 "}},
								   {{" 9999 "},
									{"99  99"},
									{" 99999"},
									{"    99"},
									{" 9999 "}}};

public:
	vector<string> get_output(int);				// seconds
	vector<string> get_output(int, int);		// minutes : seconds
	vector<string> get_output(int, int, int);	// hours : minutes : seconds
	void timer(int); // input value is seconds
};

inline string Clock::line(int dig1, int dig2, size_t idx) {
	return nums[dig1][idx] + gap + nums[dig2][idx];
};

inline array<int, 3> Clock::convert(int seconds) {
	int hours = seconds / 3600;
	seconds %= 3600;
	int minutes = seconds / 60;
	seconds %= 60;
	return {hours, minutes, seconds};
}

vector<string> Clock::get_output(int val) {
	int dig1 = val / 10;
	int dig2 = val % 10;
	vector<string> output;
	for (size_t i{0}; i < 5; i++) {
		output.emplace_back(line(dig1, dig2, i) + "\n");
	}
	return output;
};

vector<string> Clock::get_output(int val1, int val2) {
	int dig1 = val1 / 10;
	int dig2 = val1 % 10;
	int dig3 = val2 / 10;
	int dig4 = val2 % 10;
	vector<string> output;
	for (size_t i{0}; i < 5; i++) {
		output.emplace_back(line(dig1, dig2, i) + colon[i] + line(dig3, dig4, i) + "\n");
	}
	return output;
};

vector<string> Clock::get_output(int val1, int val2, int val3) {
	int dig1 = val1 / 10;
	int dig2 = val1 % 10;
	int dig3 = val2 / 10;
	int dig4 = val2 % 10;
	int dig5 = val3 / 10;
	int dig6 = val3 % 10;
	vector<string> output;
	for (size_t i{0}; i < 5; i++) {
		output.emplace_back(line(dig1, dig2, i) + colon[i] + line(dig3, dig4, i) + colon[i] + line(dig5, dig6, i) + "\n");
	}
	return output;
};

void Clock::timer(int sec) {
	while (sec--) {
		cout << "\033[2J\033[H";
		auto [hours, minutes, seconds] = convert(sec);
		if (hours) {
			auto print = get_output(hours, minutes, seconds);
			for (const auto& p : print) cout << p;
		}
		else if (minutes) {
			auto print = get_output(minutes, seconds);
			for (const auto& p : print) cout << p;
		}
		else if (seconds) {
			auto print = get_output(seconds);
			for (const auto& p : print) cout << p;
		}
		cout.flush();
		this_thread::sleep_for(chrono::seconds(1));
	}
}

#endif