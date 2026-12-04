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


long brute_barcode(string &s)
{
    vector<size_t>      indices;
    unordered_set<char> letters;
    for (size_t i = 0; i != s.length(); ++i) {
        if (s[i] != '?') {
            indices.push_back(i);
            letters.insert(s[i]);
        }
    }

    string alphabet(letters.begin(), letters.end());
    size_t n = alphabet.length();
    if (n <= 1)
        return 1;

    for (size_t k = 0; true; ++k) {
        string candidate;

        for (size_t x = k + 1; x; x /= n) {
            --x;
            candidate += alphabet[x % n];
        }

        auto can_n = candidate.length();
        string barcode;
        barcode.reserve(can_n * s.size());
        for (size_t m = 0; m < s.size(); ++m)
            barcode += candidate;

        bool match = true;
        for (auto &e : indices) {
            if (barcode[e] != s[e]) {
                match = false;
                break;
            }
        }

        if (match)
            return can_n;
    }

    return 0;
}


long solve_barcode(string &s)
{
    vector<size_t> indices;

    for (size_t i = 0; i != s.size(); ++i)
        if (s[i] != '?')
            indices.push_back(i);

    for (size_t p = 1; true; ++p) {
        bool match = true;
        string instructions(p, '?');

        for (auto &i : indices) {
            char inst_out = instructions[i % p];

            if (inst_out != '?' && inst_out != s[i]) {
                match = false;
                break;
            }

            instructions[i % p] = s[i];
        }

        if (match)
            return p;
    }
}


int main()
{
    vector<string> lines;
    get_lines(lines, "inputs/04.txt");

    long silver = 0;
    long gold   = 0;

    string mega_barcode = "";
    for (auto &e : lines) {
        silver += solve_barcode(e);
        mega_barcode += e;
    }

    gold = solve_barcode(mega_barcode);

    cout << silver << "\n";
    cout << gold   << "\n";

    return 0;
}
