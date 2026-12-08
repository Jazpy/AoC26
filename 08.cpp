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


string brute_solve(string seed, long start, long l)
{
    long step = 1;

    while (seed.size() < start + l) {
        string sub = seed.substr(step - 1, step);
        std::reverse(sub.begin(), sub.end());
        seed += sub;
        ++step;
    }

    return seed.substr(start - 1, l);
}


long find_step(long i, long s)
{
    if (i < s)
        return 0;

    long lo = 0, hi = 10000000000;
    while (true) {
        long n = lo + (hi - lo) / 2;
        long n_s = s + (((n - 1) * ((n - 1) + 1)) / 2);
        long n_e = s + ((n * (n + 1)) / 2) - 1;

        if (i >= n_s && i <= n_e) {
            return n;
        }

        if (i > n_e)
            lo = n + 1;
        else
            hi = n - 1;
    }

    return 0;
}


char get_char(string &seed, long i)
{
    long s = seed.size();

    while (i >= s) {
        long n = find_step(i, s);
        long offset = i - (s + n * (n - 1) / 2);
        i = 2 * n - 2 - offset;
    }

    return seed[i];
}


string smart_solve(string &seed, long start, long l)
{
    string ret = "";
    for (size_t i = 0; i != l; ++i)
        ret += get_char(seed, start - 1 + i);
    return ret;
}


int main()
{
    vector<string> lines;
    get_lines(lines, "inputs/08.txt");

    string seed;
    long start, l;

    for (auto &e : lines) {
        if (e.find("Seed: ") == 0)
            seed = e.substr(6);
        else if (e.find("Password start: ") == 0)
            start = std::stol(e.substr(16));
        else if (e.find("Password length: ") == 0)
            l = std::stol(e.substr(17));
    }

    cout << brute_solve(seed, start, l) << "\n";
    cout << smart_solve(seed, start + 100000000000000, l) << "\n";

    return 0;
}
