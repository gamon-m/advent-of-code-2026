#include <cstdio>
#include <fstream>
#include <ranges>
#include <string>
#include <vector>

int find_next_tree_pos(std::vector<char> row, int pos)
{
	pos++;
	for (int i = pos; i < (int)row.size(); i++)
	{
		if (row[i] == '#')
		{
			return i;
		}
	}
	return -1;
}

std::vector<std::vector<char>> forest_from_file(std::string path)
{
	std::ifstream input(path);
	std::string line = {};
	std::vector<std::vector<char>> forest;

	while (std::getline(input, line))
	{
		const std::vector<char> row(line.begin(), line.end());
		forest.push_back(row);
	}

	return forest;
}

int squares_in_forest(std::vector<std::vector<char>> forest)
{
	int squares = 0;
	for (const auto [idx, row] : forest | std::views::enumerate)
	{
		int pos = -1;
		int tree_distance = 0;

		while (pos < (int)row.size())
		{
			int init_tree = find_next_tree_pos(row, pos);
			if (init_tree == -1)
				break;
			pos = init_tree;

			int next_tree = find_next_tree_pos(row, pos);
			if (next_tree == -1)
				break;
			pos = next_tree - 1;

			while (true)
			{
				int tree = find_next_tree_pos(row, pos);
				if (tree == -1)
				{
					init_tree = next_tree;
					pos = next_tree - 1;
					break;
				}
				pos = tree;

				tree_distance = tree - init_tree;
				const int y_target = idx + tree_distance;

				if (y_target < (int)forest.size() &&
				    forest[idx + tree_distance][init_tree] == '#' &&
				    forest[idx + tree_distance][tree] == '#')
				{
					squares++;
					tree_distance = 0;
				}
			}
		}
	}

	return squares;
}

int main()
{
	std::printf("Expected 1, got: %i\n", squares_in_forest(forest_from_file(INPUTS_PATH "1sq1.txt")));
	std::printf("Expected 1, got: %i\n", squares_in_forest(forest_from_file(INPUTS_PATH "1sq2.txt")));
	std::printf("Expected 1, got: %i\n", squares_in_forest(forest_from_file(INPUTS_PATH "1sq3.txt")));
	std::printf("Expected 1, got: %i\n", squares_in_forest(forest_from_file(INPUTS_PATH "1sq4.txt")));
	std::printf("Expected 6, got: %i\n", squares_in_forest(forest_from_file(INPUTS_PATH "6sq1.txt")));
	std::printf("Expected 5, got: %i\n", squares_in_forest(forest_from_file(INPUTS_PATH "5sq1.txt")));
	std::printf("Expected 196, got: %i\n", squares_in_forest(forest_from_file(INPUTS_PATH "196sq.txt")));
	std::printf("Assessment, got: %i\n", squares_in_forest(forest_from_file(INPUTS_PATH "day03.txt")));
}
