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
#include <set>


using std::cout;
using std::vector;
using std::string;
using std::map;
using std::pair;
using std::unordered_set;
using std::set;


void get_lines(vector<string> &lines, string filename)
{
    string         line;
    std::ifstream  f(filename);

    while (std::getline(f, line))
        if (line.size() > 0)
            lines.push_back(line);
}


long oct(long n) {
    long ret  = 0;
    long tens = 1;

    while (n > 0) {
        ret += (n % 8) * tens;
        n /= 8;
        tens *= 10;
    }

    return ret;
}


long op(long s, size_t opidx)
{
    long ret = s;

    switch(opidx) {
        case 0:
            break;
        case 1:
            ret = ret * 10 + 9;
            break;
        case 2:
            ret = ret / 10;
            break;
        case 3:
            ret = ret * 9;
            break;
        case 4:
            ret = ret / 2;
            break;
        case 5:
            ret = ret * 5;
            break;
        case 6:
            ret = oct(ret);
            break;
        case 7: {
            string t = std::to_string(s);
            std::replace(t.begin(), t.end(), '1', '9');
            ret = std::stol(t);
            break;
        } case 8: {
            string t = std::to_string(s);
            std::replace(t.begin(), t.end(), '0', '2');
            ret = std::stol(t);
            break;
        } case 9:
            ret = ret * 10 + 3;
            break;
    }

    return ret >= 10000 ? s : ret;
}


void solve(unordered_set<long> &sol, set<pair<long, size_t>> &cache, long s, size_t ops)
{
    if (cache.contains({s, ops}))
        return;
    cache.insert({s, ops});

    if (ops == 0) {
        sol.insert(s);
        return;
    }

    for (size_t i = 0; i != 10; ++i)
        solve(sol, cache, op(s, i), ops - 1);
}


int main()
{
    vector<string> lines;
    get_lines(lines, "inputs/05.txt");

    long silver = 0;
    long gold   = 0;

    unordered_set<long> silver_set, gold_set;
    set<pair<long, size_t>> cache;
    solve(silver_set, cache, 0, 3);
    cache.clear();
    solve(gold_set, cache, 0, 500);

    for (auto &e : silver_set)
        silver += e;
    for (auto &e : gold_set)
        gold += e;

    cout << silver << "\n";
    cout << gold << "\n";

    return 0;
}
