#include <algorithm>
#include <corecrt_wstdio.h>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <map>
#include <string>
#include <utility>
#include <vector>
int main()
{
	std::ifstream stream(INPUTS_PATH "day01.txt");

	if (!stream.is_open())
	{
		std::cerr << "Error opening file";
		return 1;
	}

	std::map<int, int> numbers;

	std::string s;

	while (std::getline(stream, s))
	{
		std::size_t pos;
		int n = std::stoi(s, &pos);

		if (numbers.find(n) != numbers.end())
		{
			numbers[n] += 1;
		}
		else
		{
			numbers[n] = 1;
		}
	}

	std::vector<std::pair<int, int>> pairs;
	for (auto itr = numbers.begin(); itr != numbers.end(); ++itr)
		pairs.push_back(*itr);

	std::sort(pairs.begin(), pairs.end(), [](std::pair<int, int> &a, std::pair<int, int> &b)
	          { return a.second > b.second; });

	int a, b, c;
	a = pairs[0].first;
	b = pairs[1].first;
	c = pairs[2].first;
	int sum = a * b * c;

	std::printf("Sum of most common: %i\n", sum);

	std::sort(pairs.begin(), pairs.end(), [](std::pair<int, int> &a, std::pair<int, int> &b)
	          { return a.second < b.second; });

	a = pairs[0].first;
	b = pairs[1].first;
	c = pairs[2].first;
	sum = a * b * c;
	std::printf("Sum of least common: %i\n", sum);
}
