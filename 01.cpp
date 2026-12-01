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
  get_lines(lines, "inputs/01.txt");

  long silver = 0;
  long gold   = 0;
  map<long, long> counts;
  for (auto &e : lines)
    counts[std::stoi(e)] += 1;

  vector<pair<long, long>> scounts(counts.begin(), counts.end());
  vector<pair<long, long>> gcounts(counts.begin(), counts.end());
  std::partial_sort(scounts.begin(), scounts.begin() + 3, scounts.end(),
    [](const auto &a, const auto &b) {
      return a.second > b.second;
    });
  std::partial_sort(gcounts.begin(), gcounts.begin() + 3, gcounts.end(),
    [](const auto &a, const auto &b) {
      return a.second < b.second;
    });

  silver = scounts[0].first * scounts[1].first * scounts[2].first;
  gold   = gcounts[0].first * gcounts[1].first * gcounts[2].first;
  cout << silver << "\n";
  cout << gold   << "\n";

  return 0;
}
