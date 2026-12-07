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
#include <z3++.h>
#include <stdexcept>


using std::cout;
using std::vector;
using std::string;
using std::map;
using std::pair;
using std::unordered_set;


struct Location
{
    string id;
    int    op;
    long   x = 0, y = 0;
    string a, b;
};


void get_lines(vector<string> &lines, string filename)
{
    string         line;
    std::ifstream  f(filename);

    while (std::getline(f, line))
        if (line.size() > 0)
            lines.push_back(line);
}


void parse(map<string, size_t> &locmap, vector<Location> &locs, vector<string> &lines,
           map<string, pair<long, long>> &cache)
{
    std::regex at(R"(^([A-Z]+) is at ([+-]?\d+),([+-]?\d+)\s*$)");
    std::regex from(R"(^([A-Z]+) is ([+-]?\d+),([+-]?\d+) from ([A-Z]+)\s*$)");
    std::regex between(R"(^([A-Z]+) is between ([A-Z]+) and ([A-Z]+)\s*$)");

    for (auto &e : lines) {
        Location loc;
        std::smatch m;

        if (std::regex_match(e, m, at)) {
            loc.id = m[1].str();
            loc.op = 0;
            loc.x  = std::stol(m[2].str());
            loc.y  = std::stol(m[3].str());
            cache[loc.id] = {loc.x, loc.y};
        }
        else if (std::regex_match(e, m, from)) {
            loc.id = m[1].str();
            loc.op = 1;
            loc.x  = std::stol(m[2].str());
            loc.y  = std::stol(m[3].str());
            loc.a  = m[4].str();
        }
        else if (std::regex_match(e, m, between)) {
            loc.id = m[1].str();
            loc.op = 2;
            loc.a  = m[2].str();
            loc.b  = m[3].str();
        }

        locmap[loc.id] = locs.size();
        locs.push_back(loc);
    }
}


pair<long, long> eval(const string &id, vector<Location> &locs,
                      map<string, size_t> &locmap, map<string, pair<long, long>> &cache)
{
    if (cache.count(id))
        return cache[id];

    Location &loc = locs[locmap[id]];
    pair<long, long> ret;

    switch (loc.op) {
        // AT
        case 0: {
            ret = {loc.x, loc.y};
            break;
        // FROM
        } case 1: {
            auto subpos = eval(loc.a, locs, locmap, cache);
            ret = {subpos.first + loc.x, subpos.second + loc.y};
            break;
        // BETWEEN
        } case 2: {
            auto subpos_a = eval(loc.a, locs, locmap, cache);
            auto subpos_b = eval(loc.b, locs, locmap, cache);
            ret = {(subpos_a.first  + subpos_b.first)  / 2,
                   (subpos_a.second + subpos_b.second) / 2};
            break;
        }
    }

    cache[id] = ret;
    return ret;
}


pair<long, long> z3solve(vector<Location> &locs)
{
    z3::context ctx;
    z3::solver solver(ctx);

    auto x = [&](const string &id) {
        return ctx.real_const((id + "_x").c_str());
    };

    auto y = [&](const string &id) {
        return ctx.real_const((id + "_y").c_str());
    };

    for (auto &loc : locs) {
        switch (loc.op) {
            // AT
            case 0: {
                solver.add(x(loc.id) == ctx.int_val(loc.x));
                solver.add(y(loc.id) == ctx.int_val(loc.y));
                break;
            }
            // FROM
            case 1: {
                solver.add(x(loc.id) == x(loc.a) + ctx.int_val(loc.x));
                solver.add(y(loc.id) == y(loc.a) + ctx.int_val(loc.y));
                break;
            }
            // BETWEEN
            case 2: {
                solver.add(2 * x(loc.id) == x(loc.a) + x(loc.b));
                solver.add(2 * y(loc.id) == y(loc.a) + y(loc.b));
                break;
            }
        }
    }

    if (solver.check() != z3::sat)
        throw std::runtime_error("No solution found");

    z3::model model = solver.get_model();

    return {
        model.eval(x("X"), true).get_numeral_int64(),
        model.eval(y("X"), true).get_numeral_int64()
    };
}


int main()
{
    vector<string> lines;
    get_lines(lines, "inputs/07.txt");

    map<string, size_t> locmap;
    vector<Location>    locs;
    map<string, pair<long, long>> cache;
    parse(locmap, locs, lines, cache);

    auto silver = eval("SHOVEL", locs, locmap, cache);
    auto gold   = z3solve(locs);

    cout << silver.first << "," << silver.second << "\n";
    cout << gold.first << "," << gold.second << "\n";

    return 0;
}
