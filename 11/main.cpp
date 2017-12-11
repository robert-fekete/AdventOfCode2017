#include <fstream>
#include <iostream>
#include <string>
#include <algorithm>
#include <map>
#include <sstream>
#include <vector>
#include <functional>

using namespace std;

int solve_first(istream&);
int solve_second(istream&);

int main(int argc, char* argv[])
{
  cout << solve_first(stringstream("se,sw,se,sw,sw")) << endl;  // 3
  cout << solve_first(stringstream("ne,ne,ne")) << endl;  // 3
  cout << solve_first(stringstream("ne,ne,sw,sw")) << endl;  // 0
  cout << solve_first(stringstream("ne,ne,s,s")) << endl;  // 2
  cout << solve_first(stringstream("ne,ne,s,s,nw")) << endl;  // 1
    cout << solve_second(stringstream("s,s,s,s,n,n,n,n")) << endl;  // 4

	auto f = ifstream("input.txt");
	if (f.is_open()){
		cout << solve_first(f) << endl;
		f.clear();
		f.seekg(0, ios::beg);
		cout << solve_second(f) << endl;
	}
	else{
		cout << "File not found" << endl;
	}

	return 0;
}

class hexvector
{
  int ne = 0;
  int n = 0;
  int nw = 0;

public:
  hexvector(int ne, int n, int nw)
    : ne(ne), n(n), nw(nw)
  {}

  static hexvector create_unit(string& direction)
  {
    if (direction == "n")
    {
      return hexvector{ 0, 1, 0 };
    }
    if (direction == "s")
    {
      return hexvector{ 0, -1, 0 };
    }
    if (direction == "ne")
    {
      return hexvector{ 1, 0, 0 };
    }
    if (direction == "sw")
    {
      return hexvector{ -1, 0, 0 };
    }
    if (direction == "nw")
    {
      return hexvector{ 0, 0, 1 };
    }
    if (direction == "se")
    {
      return hexvector{ 0, 0, -1 };
    }
  }

  void add(const hexvector& other)
  {
    n += other.n;
    ne += other.ne;
    nw += other.nw;
  }

  int length() const
  {
    return abs(n) + abs(ne) + abs(nw);
  }

  void reduce()
  {
    if ((ne < 0 && nw < 0) || (nw > 0 && nw > 0))
    {
      if (abs(ne) < abs(nw))
      {
        nw -= ne;
        n += ne;
        ne -= ne;
      }
      else
      {
        n += nw;
        ne -= nw;
        nw -= nw;
      }
    }
    if ((ne < 0 && n > 0) || (ne > 0 && n < 0))
    {
      if (abs(n) < abs(ne))
      {
        nw += n;
        ne += n;
        n -= n;
      }
      else
      {
        n += ne;
        nw -= ne;
        ne -= ne;
      }
    }
    if ((nw < 0 && n > 0) || (nw > 0 && n < 0))
    {
      if (abs(n) < abs(nw))
      {
        nw += n;
        ne += n;
        n -= n;
      }
      else
      {
        n += nw;
        ne -= nw;
        nw -= nw;
      }
    }
  }

  void print() const
  {
    cout << "ne: " << ne << " n: " << n << " nw: " << nw << endl;
  }
private:

  void reduce_in_absulate_value(int offset)
  {
    if (n > 0)
    {
      n -= offset;
    }
    else
    {
      n += offset;
    }
    if (ne > 0)
    {
      ne -= offset;
    }
    else
    {
      ne += offset;
    }
    if (nw > 0)
    {
      nw -= offset;
    }
    else
    {
      nw += offset;
    }
  }
};

vector<hexvector> parse(istream& input)
{
  string line;
  getline(input, line);
  stringstream line_parser{ line };

  string token;
  vector<hexvector> result;
  while (!line_parser.eof())
  {
    getline(line_parser, token, ',');
    if (token != "")
    {
      result.push_back(hexvector::create_unit(token));
    }
  }

  return result;
}

int solve_first(istream& input){

  hexvector position(0, 0, 0);
  auto steps = parse(input);

  for (auto step : steps)
  {
    position.add(step);
  }
  position.reduce();
  return position.length();
}

int solve_second(istream& input){

  hexvector position(0, 0, 0);
  auto steps = parse(input);
  int max_dist = 0;
  for (auto step : steps)
  {
    position.add(step);
    position.reduce();
    if (max_dist < position.length())
    {
      max_dist = position.length();
    }
  }
  return max_dist;
}

