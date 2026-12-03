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
#include <unordered_set>

using std::cout;
using std::vector;
using std::string;
using std::map;
using std::pair;
using std::unordered_set;

void get_lines(vector<string> &lines, string filename)
{
  string         line;
  std::ifstream  f(filename);

  while (std::getline(f, line))
    if (line.size() > 0)
      lines.push_back(line);
}


void populate(vector<string> &lines,
    vector<vector<long>> &vtrees, vector<unordered_set<long>> &strees)
{
    for (auto &l : lines){
        vector<long>        ivtrees;
        unordered_set<long> istrees;
        for (size_t i = 0; i != l.size(); ++i) {
            if (l[i] == '#') {
                ivtrees.push_back(i);
                istrees.insert(i);
            }
        }

        vtrees.push_back(ivtrees);
        strees.push_back(istrees);
    }
}


long solve_silver(vector<vector<long>> &vtrees, vector<unordered_set<long>> &strees)
{
    long ret = 0;

    for (size_t row = 0; row != vtrees.size(); ++row) {
        vector<pair<long, long>> pairs;
        for (size_t i = 0; i < vtrees[row].size(); i++) {
            for (size_t j = i + 1; j < vtrees[row].size(); j++)
                pairs.emplace_back(vtrees[row][i], vtrees[row][j]);
        }

        for (auto &e : pairs) {
            auto len = e.second - e.first;
            if (row + len >= vtrees.size())
                continue;

            if (strees[row + len].contains(e.first) && strees[row + len].contains(e.second))
                ret += 1;
        }
    }

    return ret;
}


long solve_gold(vector<vector<long>> &vtrees, vector<unordered_set<long>> &strees)
{
    long ret = 0;

    for (size_t row = 0; row != vtrees.size(); ++row) {
        for (size_t c1 : vtrees[row]) {
            for (size_t inner_row = 0; inner_row < vtrees.size(); ++inner_row) {
                for (size_t c2 : vtrees[inner_row]) {
                    long dr = inner_row - row;
                    long dc = c2 - c1;

                    // upper edge
                    if (dr > dc || dr <= -dc)
                        continue;

                    long r3 = row + dc;
                    long c3 = c1 - dr;

                    long r4 = inner_row + dc;
                    long c4 = c2 - dr;

                    if (r3 >= vtrees.size() || r4 >= vtrees.size())
                        continue;

                    if (strees[r3].contains(c3) && strees[r4].contains(c4))
                        ++ret;
                }
            }
        }
    }

    return ret;
}


int main()
{
  vector<string> lines;
  get_lines(lines, "inputs/03.txt");

  vector<vector<long>>        vtrees;
  vector<unordered_set<long>> strees;
  populate(lines, vtrees, strees);

  long silver = solve_silver(vtrees, strees);
  long gold   = solve_gold(vtrees, strees);

  cout << silver << "\n";
  cout << gold   << "\n";

  return 0;
}
