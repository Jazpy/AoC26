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


struct Instruction
{
    int  op;
    long operand;

    int  cond_dir = 1;
    long cond_operand = std::numeric_limits<long>::lowest();

    long eval(long acc) const
    {
        if (cond_dir == 1 ? acc > cond_operand : acc < cond_operand)
            return op * acc + operand;

        return acc;
    }
};


void get_lines(vector<string> &lines, string filename)
{
    string         line;
    std::ifstream  f(filename);

    while (std::getline(f, line))
        if (line.size() > 0)
            lines.push_back(line);
}


long solve_gold(vector<Instruction> &instructions)
{
    long ret = 0;
    vector<pair<long, long>> intervals = {{2026, 2026}};

    for (long i = instructions.size() - 1; i >= 0; --i) {
        auto curr_i = instructions[i];
        vector<pair<long, long>> next_intervals;

        auto add = [&](long l, long h) {
            if (l <= h)
                next_intervals.push_back({l, h});
        };

        for (auto [l, h] : intervals) {
            long pre_h = (h - curr_i.operand) / curr_i.op;
            long pre_l = (l - curr_i.operand) / curr_i.op;

            if (pre_h < pre_l)
                std::swap(pre_h, pre_l);

            if (curr_i.cond_dir == 1) {
                // Skipped
                add(l, std::min(curr_i.cond_operand, h));
                // Executed
                if (pre_h > curr_i.cond_operand)
                    add(std::max(pre_l, curr_i.cond_operand + 1), pre_h);
            } else {
                add(std::max(curr_i.cond_operand, l), h);
                if (pre_l < curr_i.cond_operand)
                    add(pre_l, std::min(pre_h, curr_i.cond_operand - 1));
            }
        }

        std::sort(next_intervals.begin(), next_intervals.end());
        intervals.clear();

        auto curr_interval = next_intervals[0];
        for (size_t j = 1; j != next_intervals.size(); ++j) {
            auto next_interval = next_intervals[j];
            if (next_interval.first <= curr_interval.second + 1) {
                curr_interval.second = std::max(curr_interval.second, next_interval.second);
            } else {
                intervals.push_back(curr_interval);
                curr_interval = next_interval;
            }
        }
        intervals.push_back(curr_interval);
    }

    for (auto [l, h] : intervals)
        ret += h - l + 1;

    return ret;
}


int main()
{
    long silver = 2026, gold = 0;

    vector<string> lines;
    get_lines(lines, "inputs/11.txt");

    vector<Instruction> instructions;
    std::regex re(
        R"(acc = (?:acc \+ (-?\d+)|(-?\d+) - acc)(?: if acc ([<>]) (-?\d+))?)"
    );

    for (auto &e : lines) {
        std::smatch m;
        std::regex_match(e, m, re);

        Instruction i;

        if (m[1].matched) {
            i.op = 1;
            i.operand = std::stol(m[1]);
        } else {
            i.op = -1;
            i.operand = std::stol(m[2]);
        }

        if (m[3].matched) {
            i.cond_dir = m[3] == ">" ? 1 : -1;
            i.cond_operand = std::stol(m[4]);
        }

        instructions.push_back(i);
    }

    for (auto &e : instructions)
        silver = e.eval(silver);
    gold = solve_gold(instructions);

    cout << silver << "\n";
    cout << gold   << "\n";

    return 0;
}
