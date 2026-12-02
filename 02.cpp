#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <map>
#include <algorithm>
#include <regex>
#include <ctype.h>
#include <cmath>
#include <utility>

using std::cout;
using std::vector;
using std::string;
using std::map;
using std::pair;

void get_lines(vector<string> &lines, string filename)
{
  string         line;
  std::ifstream  f(filename);

  while (std::getline(f, line))
    if (line.size() > 0)
      lines.push_back(line);
}


int main()
{
  vector<string> lines;
  get_lines(lines, "inputs/02.txt");
  string s = lines[0];
  long   r = 0;

  long silver = 0;
  long gold   = 0;

  map<char, long> counts;

  for (auto &c : s) {
    do {
      silver += 1;
    } while (c != "roygbv"[silver % 6]);

    counts[c] += 1;
  }

  for (size_t i = 0; i != s.length(); ++i) {
    auto furthest = gold;
    auto step     = 6;
    while (counts["roygbv"[((furthest % 6) + 6) % 6]] == 0) {
        furthest -= 1;
        step     -= 1;
    }

    counts["roygbv"[((furthest % 6) + 6) % 6]] -= 1;
    gold += step;
  }

  cout << silver << "\n";
  cout << gold   << "\n";

  return 0;
}
