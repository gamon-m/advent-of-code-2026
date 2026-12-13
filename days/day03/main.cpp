#include <cstdio>
#include <fstream>
#include <ranges>
#include <string>
#include <vector>

struct Pos
{
	int x;
	int y;
};

Pos get_tree_distance(Pos start_tree, Pos end_tree)
{
	int x_dist = end_tree.x - start_tree.x;
	int y_dist = end_tree.y - start_tree.y;
	return {x_dist, y_dist};
}

int find_next_tree_in_row(const std::vector<char> &row, int pos)
{
	pos++;
	if (pos >= (int)row.size())
		return -1;

	for (int i = pos; i < (int)row.size(); i++)
	{
		if (row[i] == '#')
		{
			return i;
		}
	}
	return -1;
}

bool pos_out_of_bounds(Pos pos, int max_x, int max_y)
{
	if (pos.x < 0)
		return true;
	if (pos.y < 0)
		return true;
	if (pos.x >= max_x)
		return true;
	if (pos.y >= max_y)
		return true;
	return false;
}

Pos find_next_tree_in_forest(const std::vector<std::vector<char>> &forest, Pos init_pos, Pos pos)
{
	pos.x++;
	if (pos.x >= (int)forest[0].size())
	{
		pos.x = init_pos.x + 1;
		++pos.y;
		if (pos.y >= (int)forest.size())
			return {-1, -1};
	}

	for (int y = pos.y; y < (int)forest.size(); ++y)
	{
		int row_start = (y == pos.y) ? pos.x : init_pos.x + 1;
		for (int x = row_start; x < (int)forest[0].size(); ++x)
		{
			if (forest[y][x] == '#')
			{
				return {x, y};
			}
		}
	}

	return {-1, -1};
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
			int init_tree = find_next_tree_in_row(row, pos);
			if (init_tree == -1)
				break;
			pos = init_tree;

			int next_tree = find_next_tree_in_row(row, pos);
			if (next_tree == -1)
				break;
			pos = next_tree - 1;

			while (true)
			{
				int tree = find_next_tree_in_row(row, pos);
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

int squares_in_forest_with_rotation(const std::vector<std::vector<char>> &forest)
{
	int squares = 0;
	for (const auto [idx, row] : forest | std::views::enumerate)
	{
		Pos pos = {-1, (int)idx};
		Pos tree_distance = {0, 0};

		while (pos.x < (int)row.size())
		{
			Pos init_tree = {find_next_tree_in_row(row, pos.x), (int)idx};
			if (init_tree.x == -1)
				break;
			pos = init_tree;

			Pos next_tree = {find_next_tree_in_row(row, pos.x), (int)idx};

			while (true)
			{
				Pos tree = find_next_tree_in_forest(forest, init_tree, pos);
				if (tree.x == -1)
				{
					pos = next_tree;
					--pos.x;
					break;
				}
				pos = tree;

				tree_distance = get_tree_distance(init_tree, tree);
				Pos check_square_1 = {init_tree.x - tree_distance.y, init_tree.y + tree_distance.x};
				Pos check_square_2 = {tree.x - tree_distance.y, tree.y + tree_distance.x};

				if (!pos_out_of_bounds(check_square_1, int(forest[0].size()), int(forest.size())) &&
				    !pos_out_of_bounds(check_square_2, int(forest[0].size()), int(forest.size())) &&
				    forest[check_square_1.y][check_square_1.x] == '#' &&
				    forest[check_square_2.y][check_square_2.x] == '#')
				{
					squares++;
					tree_distance = {0, 0};
				}
			}

			if (next_tree.x == -1)
				break;
		}
	}

	return squares;
}

int main()
{
	std::printf("Expected 1, got: %i\n", squares_in_forest_with_rotation(forest_from_file(INPUTS_PATH "1sq1.txt")));
	std::printf("Expected 1, got: %i\n", squares_in_forest_with_rotation(forest_from_file(INPUTS_PATH "1sq2.txt")));
	std::printf("Expected 1, got: %i\n", squares_in_forest_with_rotation(forest_from_file(INPUTS_PATH "1sq3.txt")));
	std::printf("Expected 1, got: %i\n", squares_in_forest_with_rotation(forest_from_file(INPUTS_PATH "1sq4.txt")));
	std::printf("Expected 1, got: %i\n", squares_in_forest_with_rotation(forest_from_file(INPUTS_PATH "1sq5.txt")));
	std::printf("Expected 6, got: %i\n", squares_in_forest_with_rotation(forest_from_file(INPUTS_PATH "6sq1.txt")));
	std::printf("Expected 5, got: %i\n", squares_in_forest_with_rotation(forest_from_file(INPUTS_PATH "5sq1.txt")));
	std::printf("Expected 196, got: %i\n", squares_in_forest_with_rotation(forest_from_file(INPUTS_PATH "196sq.txt")));
	std::printf("Assessment, got: %i\n", squares_in_forest_with_rotation(forest_from_file(INPUTS_PATH "day03.txt")));
}
