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


unordered_set<int> open_neighbors(const vector<string> &mat, size_t r, size_t c)
{
    unordered_set<int> ret, forced;

    size_t rows = mat.size();
    size_t cols = mat[0].size();
    char   t    = mat[r][c];

    static const string open[] = {
        ".|LJ", // up
        ".-FL", // right
        ".|F7", // down
        ".-7J"  // left
    };

    if (r > 0 &&
        open[0].find(t) != string::npos &&
        open[2].find(mat[r-1][c]) != string::npos) {
        ret.insert(0);
        if (mat[r-1][c] != '.')
            forced.insert(0);
    }

    if (c + 1 < cols &&
        open[1].find(t) != string::npos &&
        open[3].find(mat[r][c+1]) != string::npos) {
        ret.insert(1);
        if (mat[r][c+1] != '.')
            forced.insert(1);
    }

    if (r + 1 < rows &&
        open[2].find(t) != string::npos &&
        open[0].find(mat[r+1][c]) != string::npos) {
        ret.insert(2);
        if (mat[r+1][c] != '.')
            forced.insert(2);
    }

    if (c > 0 &&
        open[3].find(t) != string::npos &&
        open[1].find(mat[r][c-1]) != string::npos) {
        ret.insert(3);
        if (mat[r][c-1] != '.')
            forced.insert(3);
    }

    return forced.size() == 2 ? forced : ret;
}


char map_neighbors(const unordered_set<int> &neighbors)
{
    bool u = neighbors.count(0);
    bool r = neighbors.count(1);
    bool d = neighbors.count(2);
    bool l = neighbors.count(3);

    if (u && d) return '|';
    if (r && l) return '-';
    if (r && d) return 'F';
    if (d && l) return '7';
    if (u && r) return 'L';
    if (u && l) return 'J';

    return '.';
}


long fill_iterative(vector<string> &mat)
{
    long ret    = 0;
    size_t rows = mat.size();
    size_t cols = mat[0].size();

    while (true) {
        bool added = false;

        for (size_t r = 0; r != rows; ++r) {
            for (size_t c = 0; c != cols; ++c) {
                char t = mat[r][c];
                if (t != '.')
                    continue;

                auto neighbors = open_neighbors(mat, r, c);

                if (neighbors.size() == 2) {
                    mat[r][c] = map_neighbors(neighbors);
                    added = true;
                }
            }
        }

        if (!added)
            break;
    }

    map<char, long> print_times = {{'|', 2}, {'-', 3}, {'F', 5}, {'7', 7}, {'L', 11}, {'J', 13}};
    long missed = 0;
    for (size_t r = 0; r != rows; ++r) {
        for (size_t c = 0; c != cols; ++c) {
            char t = mat[r][c];
            if (t != '.' && t != '#')
                ret += print_times.at(t) * (1 + r + 1000 * c);
            if (t == '.')
                missed += 1;
        }
    }
    cout << missed << std::endl;
    return ret;
}


// I prompted, sue me.
struct GoldSolver {
    enum { BLOCKED = -1, UNKNOWN = 0, CONNECTED = 1 };

    using Board = vector<vector<int>>;

    int rows, cols, total = 0;
    const vector<string> &mat;

    GoldSolver(const vector<string> &m)
        : rows(m.size()), cols(m[0].size()), mat(m) {}

    int neighbor(int i, int d)
    {
        switch (d) {
            case 0: return i - cols;
            case 1: return i + 1;
            case 2: return i + cols;
            default: return i - 1;
        }
    }

    bool set_edge(Board &b, int i, int d, int value)
    {
        if (b[i][d] != UNKNOWN)
            return b[i][d] == value;

        b[i][d] = value;
        b[neighbor(i, d)][(d + 2) % 4] = value;

        return true;
    }

    bool initialize(Board &b)
    {
        const int dr[] = {-1, 0, 1, 0};
        const int dc[] = {0, 1, 0, -1};
        const string open[] = {"|LJ", "-FL", "|F7", "-7J"};

        b = Board(rows * cols, vector<int>(4, UNKNOWN));

        // Block boundaries and obstructions.
        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < cols; ++c) {
                total += mat[r][c] != '#';

                for (int d = 0; d < 4; ++d) {
                    int nr = r + dr[d];
                    int nc = c + dc[d];

                    if (mat[r][c] == '#' ||
                        nr < 0 || nr >= rows ||
                        nc < 0 || nc >= cols ||
                        mat[nr][nc] == '#')
                        b[r * cols + c][d] = BLOCKED;
                }
            }
        }

        // Initialize known traces.
        for (int i = 0; i < rows * cols; ++i) {
            char t = mat[i / cols][i % cols];

            if (t == '.' || t == '#')
                continue;

            for (int d = 0; d < 4; ++d) {
                int value = open[d].find(t) != string::npos
                          ? CONNECTED : BLOCKED;

                if (!set_edge(b, i, d, value))
                    return false;
            }
        }

        return true;
    }

    // DSU: negative values represent component sizes.
    int root(vector<int> &p, int i)
    {
        if (p[i] < 0)
            return i;

        return p[i] = root(p, p[i]);
    }

    bool prune_cycles(Board &b, bool &changed)
    {
        vector<int> p(rows * cols, -1);

        // Build connected components.
        for (int i = 0; i < rows * cols; ++i) {
            for (int d = 1; d <= 2; ++d) {
                if (b[i][d] != CONNECTED)
                    continue;

                int a = root(p, i);
                int z = root(p, neighbor(i, d));

                if (a == z) {
                    if (-p[a] != total)
                        return false;
                } else {
                    if (p[a] > p[z])
                        std::swap(a, z);

                    p[a] += p[z];
                    p[z] = a;
                }
            }
        }

        // Block edges that would close a premature cycle.
        for (int i = 0; i < rows * cols; ++i) {
            for (int d = 1; d <= 2; ++d) {
                if (b[i][d] != UNKNOWN)
                    continue;

                int a = root(p, i);
                int z = root(p, neighbor(i, d));

                if (a == z && -p[a] != total) {
                    set_edge(b, i, d, BLOCKED);
                    changed = true;
                }
            }
        }

        return true;
    }

    bool propagate(Board &b)
    {
        bool changed;

        do {
            changed = false;

            for (int i = 0; i < rows * cols; ++i) {
                if (mat[i / cols][i % cols] == '#')
                    continue;

                int connected = 0;
                int unknown   = 0;

                for (int e : b[i]) {
                    connected += e == CONNECTED;
                    unknown   += e == UNKNOWN;
                }

                // Contradiction.
                if (connected > 2 || connected + unknown < 2)
                    return false;

                // No deductions possible.
                if (connected != 2 && connected + unknown != 2)
                    continue;

                int value = connected == 2 ? BLOCKED : CONNECTED;

                for (int d = 0; d < 4; ++d) {
                    if (b[i][d] != UNKNOWN)
                        continue;

                    set_edge(b, i, d, value);
                    changed = true;
                }
            }

            if (!prune_cycles(b, changed))
                return false;

        } while (changed);

        return true;
    }

    bool solve(Board &b)
    {
        if (!propagate(b))
            return false;

        // Find the first unresolved edge.
        for (int i = 0; i < rows * cols; ++i) {
            for (int d = 1; d <= 2; ++d) {
                if (b[i][d] != UNKNOWN)
                    continue;

                // Try both possibilities.
                for (int value : {CONNECTED, BLOCKED}) {
                    Board next = b;

                    set_edge(next, i, d, value);

                    if (solve(next)) {
                        b = std::move(next);
                        return true;
                    }
                }

                return false;
            }
        }

        return true;
    }
};


long long solve_gold(vector<string> &mat)
{
    if (mat.empty() || mat[0].empty())
        return -1;

    GoldSolver s(mat);
    GoldSolver::Board b;

    if (!s.initialize(b) || s.total == 0 || !s.solve(b))
        return -1;

    const map<char, int> print_times = {
        {'|', 2}, {'-', 3},
        {'F', 5}, {'7', 7},
        {'L', 11}, {'J', 13}
    };

    long long ret = 0;

    for (int r = 0; r < s.rows; ++r) {
        for (int c = 0; c < s.cols; ++c) {
            if (mat[r][c] == '#')
                continue;

            unordered_set<int> neighbors;

            for (int d = 0; d < 4; ++d)
                if (b[r * s.cols + c][d] == GoldSolver::CONNECTED)
                    neighbors.insert(d);

            mat[r][c] = map_neighbors(neighbors);

            ret += print_times.at(mat[r][c])
                 * (1LL + r + 1000LL * c);
        }
    }

    return ret;
}


int main()
{
    vector<string> lines;
    get_lines(lines, "inputs/09.txt");

    long silver = fill_iterative(lines);
    long gold   = solve_gold(lines);

    cout << silver << "\n";
    cout << gold   << "\n";

    return 0;
}
