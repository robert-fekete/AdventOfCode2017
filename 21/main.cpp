#include <fstream>
#include <iostream>
#include <string>
#include <algorithm>
#include <map>
#include <sstream>
#include <vector>
#include <functional>
#include <set>
#include <chrono>

using namespace std;

int solve_first(istream&, int);

int main(int argc, char* argv[])
{
    cout << solve_first(stringstream("../.# => ##./#../...\n.#./..#/### => #..#/..../..../#..#"), 2) << endl;  // 12

	auto f = ifstream("input.txt");
	if (f.is_open()){
		cout << solve_first(f, 5) << endl;
		f.clear();
		f.seekg(0, ios::beg);
		//cout << solve_first(f, 18) << endl;
	}
	else{
		cout << "File not found" << endl;
	}

	return 0;
}

typedef vector<char> sequence;
typedef vector<sequence> sub_grid;

class rule
{
  set<sub_grid> starting_patterns;
	vector<vector<sub_grid>> ending_patterns;
public:
  rule(sub_grid from, sub_grid to)
  {
	  for (int i = 0; i < 4; i++) 
		{
			starting_patterns.insert(from);
			from = rotate(from);
		}

		from = flip(from);

		for (int i = 0; i < 4; i++)
		{
			starting_patterns.insert(from);
			from = rotate(from);
		}

		if (to.size() == 3)
		{
			save_in_single(to);
		}
		else
		{
			save_in_parts(to);
		}
  }

  bool is_match(sub_grid& part)
  {
    if (starting_patterns.begin()->size() != part.size())
    {
      return false;
    }

		for (auto from : starting_patterns)
		{
			if (is_match_from(from, part))
			{
				return true;
			}
		}

    return false;
  }

	vector<vector<sub_grid*>> get_enhanced()
  {
		vector<vector<sub_grid*>> result(ending_patterns.size());
		for (int i = 0; i < ending_patterns.size(); i++)
		{
			result[i] = vector<sub_grid*>(ending_patterns[i].size());
			for (int j = 0; j < ending_patterns[i].size(); j++)
			{
				result[i][j] = &ending_patterns[i][j];
			}
		}

		return result;
  }

private: 

  sub_grid rotate(sub_grid& part)
  {
    auto new_grid = sub_grid();
    for (int i = 0; i < part.size(); i++)
    {
      new_grid.push_back(sequence(part[0].size()));
    }

    for (int i = 0; i < part.size(); i++)
    {
      for (int j = 0; j < part[0].size(); j++)
      {
        new_grid[j][part.size() - i - 1] = part[i][j];
      }
    }

    return new_grid;
  }

  sub_grid flip(sub_grid& part)
  {
    auto new_grid = sub_grid();
    for (int i = 0; i < part.size(); i++)
    {
      new_grid.push_back(sequence(part[0].size()));
    }

    for (int i = 0; i < part.size(); i++)
    {
      for (int j = 0; j < part[0].size(); j++)
      {
        new_grid[part.size() - i - 1][j] = part[i][j];
      }
    }

    return new_grid;
  }

	void save_in_parts(sub_grid& to)
	{
		for (int row_offset = 0; row_offset < 2; row_offset++)
		{
			ending_patterns.push_back(vector<sub_grid>());
			for (int col_offset = 0; col_offset < 2; col_offset++)
			{
				auto segment = sub_grid();
				for (int i = 0; i < 2; i++)
				{
					segment.push_back(sequence(2));
				}

				for (int i = 0; i < 2; i++)
				{
					for (int j = 0; j < 2; j++)
					{
						segment[i][j] = to[row_offset * 2 + i][col_offset * 2 + j];
					}
				}

				ending_patterns[row_offset].push_back(segment);
			}
		}
	}

	void save_in_single(sub_grid& to)
	{
		auto row = vector<sub_grid>();
		row.push_back(to);
		ending_patterns.push_back(row);
	}

  bool is_match_from(sub_grid& from, sub_grid& part)
  {
    for (int i = 0; i < part.size(); i++)
    {
      for (int j = 0; j < part[0].size(); j++)
      {
        if (from[i][j] != part[i][j])
        {
          return false;
        }
      }
    }
		
    return true;
  }
};

class ruleset
{
  vector<rule> rules;
public: 

  void add(rule rule)
  {
    rules.push_back(rule);
  }

  vector<vector<sub_grid*>> get_enhanced(sub_grid& part)
  {
    for (auto& rule : rules)
    {
      if (rule.is_match(part))
      {
        return rule.get_enhanced();
      }
    }
    throw logic_error("No matching rule");
  }
};


class grid
{
  vector<vector<sub_grid*>> parts;
  size_t size = 0;
	size_t current_row_index = 0;
	size_t current_column_index = 0;

public:

  grid(size_t size)
		:size(size),
		parts(vector<vector<sub_grid*>>(size))
	{
		for (size_t i = 0; i < size; i++)
		{
			parts[i] = vector<sub_grid*>(size);
		}
	}

	void add(vector<vector<sub_grid*>>& sub_parts)
	{
		for (int i = 0; i < sub_parts.size(); i++)
		{
			for (int j = 0; j < sub_parts[0].size(); j++)
			{
				parts[current_row_index + i][current_column_index + j] = sub_parts[i][j];
			}
		}

		current_column_index += sub_parts.size();
		if (current_column_index >= size)
		{
			current_column_index = 0;
			current_row_index += sub_parts.size();
		}
	}

	void add(sub_grid* sub_parts)
	{
		parts[current_row_index][current_column_index] = sub_parts;
		
		current_column_index += 1;
		if (current_column_index >= size)
		{
			current_column_index = 0;
			current_row_index += 1;
		}
	}

	vector<sub_grid*> get_parts()
	{
		vector<sub_grid*> result(parts.size() * parts[0].size());
		for (int i = 0; i < parts.size(); i++)
		{
			for (int j = 0; j < parts[0].size(); j++)
			{
				result[i * parts.size() + j] = parts[i][j];
			}
		}

		return result;
	}

  int count(function<bool(char)> predicate)
  {
    int count = 0;
    for (auto& line : parts)
    {
			for (auto part : line)
			{
				for (auto& seq : *part)
				{
					for (auto& pixel : seq)
					{
						if (predicate(pixel))
						{
							count++;
						}
					}
				}
			}
    }

    return count;
  }

	size_t get_next_size()
	{
		if (parts[0][0]->size() == 2)
		{
			return size;
		}
		else
		{
			return size * 2;
		}
	}
};

class art
{
  ruleset& rules;
  grid image;

public:
  art(ruleset& rules, grid initial_grid)
    : rules(rules),
    image(initial_grid)
  {}

  void enhance()
  {
    auto parts = image.get_parts();

    auto new_image = grid(image.get_next_size());
    for (auto part : parts)
    {
      auto enhanced_part = rules.get_enhanced(*part);
      new_image.add(enhanced_part);
    }

    image = new_image;
  }

  int get_on_pixels()
  {
    return image.count([](char c) { return c == '#'; });
  }
};

sub_grid parse_pattern(string& pattern_string)
{
  sub_grid result;
  stringstream pattern_parser{ pattern_string };
  string token;
  while (!pattern_parser.eof())
  {
    getline(pattern_parser, token, '/');
    if (token != "")
    {
      result.push_back(sequence{ begin(token), end(token) });
    }
  }

  return result;
}

rule parse_line(string& line)
{
  string token;
  stringstream line_parser{ line };
  getline(line_parser, token, ' ');
  auto from = parse_pattern(token);
  getline(line_parser, token, ' ');
  getline(line_parser, token, ' ');
  auto to = parse_pattern(token);

  return rule(from, to);
}

ruleset parse(istream& input)
{
  string line;
  ruleset rules;
  while (!input.eof())
  {
    getline(input, line);
    if (line != "")
    {
      auto rule = parse_line(line);
      rules.add(rule);
    }
  }

  return rules;
}


int solve_first(istream& input, int iterations){

  auto rules = parse(input);
  auto initial_grid = grid(1);
	auto starting_grid = sub_grid{ { '.', '#', '.' },{ '.', '.', '#' },{ '#', '#', '#' } };
  initial_grid.add(&starting_grid);
  auto image = art{ rules, initial_grid };

	auto prev = std::chrono::high_resolution_clock::now();
	for (int i = 0; i < iterations; i++)
	{
		image.enhance();
		auto now = std::chrono::high_resolution_clock::now();
		cout << i << " " << std::chrono::duration_cast<std::chrono::milliseconds>(now - prev).count() << ":" << image.get_on_pixels() << endl;
		prev = now;
	}

  auto on_pixels = image.get_on_pixels();
	return on_pixels;
}

