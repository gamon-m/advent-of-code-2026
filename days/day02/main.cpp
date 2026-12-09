#include <algorithm>
#include <cstdio>
#include <fstream>
#include <iterator>
#include <map>
#include <vector>

char waypoints[6] = {'r', 'o', 'y', 'g', 'b', 'v'};

int sum_of_program(std::vector<char> program)
{
	int sum = 0, index = 0;

	for (auto entry : program)
	{
		int travelled = 0;
		bool found = false;

		while (!found)
		{
			index++;
			travelled++;

			if (index == sizeof(waypoints) / sizeof(waypoints[0]))
			{
				index = 0;
			}
			if (waypoints[index] == entry)
			{
				found = true;
				sum += travelled;
			}
		}
	}

	return sum;
}

void part_one()
{
	std::ifstream input(INPUTS_PATH "day02.txt");

	std::vector<char> program{std::istreambuf_iterator<char>(input), {}};
	std::erase_if(program, [](char c)
	              { return c == ' ' || c == '\n'; });

	int sum = sum_of_program(program);

	std::printf("%i", sum);
}

bool has_value_greater_than_zero(std::map<char, int> &input)
{
	return std::any_of(input.begin(), input.end(), [](const std::pair<char, int> &entry)
	                   { return entry.second > 0; });
}

int main()
{
	// part_one();
	std::ifstream input(INPUTS_PATH "day02.txt");

	std::map<char, int> move_counts;
	for (std::istreambuf_iterator<char> it(input), end; it != end; ++it)
	{
		if (*it != ' ' && *it != '\n')
		{
			++move_counts[*it];
		}
	}

	char optimal_order[] = {'r', 'v', 'b', 'g', 'y', 'o'};
	int order_index = 0;

	std::vector<char> program;

	while (has_value_greater_than_zero(move_counts))
	{
		char at_index = optimal_order[order_index];
		if (move_counts[at_index] > 0)
		{
			program.push_back(at_index);
			--move_counts[at_index];
		}
		else
		{
			++order_index;
		}
	}

	int sum = sum_of_program(program);

	std::printf("%i", sum);
}
