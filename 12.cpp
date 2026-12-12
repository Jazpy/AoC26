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
#include <queue>
#include <set>
#include <functional>


using std::cout;
using std::vector;
using std::string;
using std::map;
using std::pair;
using std::unordered_set;
using std::queue;
using std::set;
using std::priority_queue;

using Pos   = pair<long, long>;
using Dist  = map<pair<Pos, Pos>, long>;
using Graph = map<Pos, vector<pair<Pos, long>>>;


struct Room {
    vector<string> recursive;
    vector<string> mundane;

    Dist dist;

    void calculate_distances()
    {
        long n = mundane.size();
        vector<Pos> doors;

        dist.clear();

        for (long r = 0; r < n; r++)
            for (long c = 0; c < n; c++)
                if (r == 0 || r == n-1 || c == 0 || c == n-1)
                    if (mundane[r][c] == '.')
                        doors.push_back({r, c});

        Pos dirs[] = {{-1, 0}, {0, 1}, {1, 0}, {0, -1}};

        for (long s = 0; s + 1 < doors.size(); s++) {
            vector<vector<long>> d(n, vector<long>(n, -1));
            queue<Pos> q;

            auto [sr, sc] = doors[s];

            q.push(doors[s]);
            d[sr][sc] = 0;

            while (!q.empty()) {
                auto [r, c] = q.front();
                q.pop();

                for (auto [dr, dc] : dirs) {
                    long nr = r + dr;
                    long nc = c + dc;

                    if (nr < 0 || nr >= n || nc < 0 || nc >= n || mundane[nr][nc] != '.' || d[nr][nc] != -1)
                        continue;

                    d[nr][nc] = d[r][c] + 1;
                    q.push({nr, nc});
                }
            }

            for (long t = s + 1; t < doors.size(); t++) {
                auto [r, c] = doors[t];

                if (d[r][c] != -1)
                    dist[{doors[s], doors[t]}] = d[r][c];
            }
        }
    }
};


bool boundary(Pos p, long n)
{
    auto [r, c] = p;

    return r == 0 || r == n-1 || c == 0 || c == n-1;
}


void add_edge(Graph &graph, Pos a, Pos b, long w)
{
    graph[a].push_back({b, w});
    graph[b].push_back({a, w});
}


Dist expand(const Room &room, const map<char, Dist> &prev, long side)
{
    long width = room.recursive.size();
    long n = width * side;

    Graph graph;
    Dist result;

    for (long r = 0; r < width; r++) {
        for (long c = 0; c < width; c++) {
            char name = room.recursive[r][c];

            for (auto &[endpoints, w] : prev.at(name)) {
                auto [a, b] = endpoints;

                a.first  += r * side;
                a.second += c * side;
                b.first  += r * side;
                b.second += c * side;

                add_edge(graph, a, b, w);
            }
        }
    }

    for (auto &[p, edges] : graph) {
        auto [r, c] = p;

        Pos right = {r, c+1};
        Pos down  = {r+1, c};

        if ((c+1) % side == 0 && graph.count(right))
            add_edge(graph, p, right, 1);
        if ((r+1) % side == 0 && graph.count(down))
            add_edge(graph, p, down, 1);
    }

    set<Pos> visited;

    for (auto &[start, edges] : graph) {
        if (visited.count(start))
            continue;

        vector<Pos> doors;
        queue<Pos> q;

        q.push(start);
        visited.insert(start);

        while (!q.empty()) {
            Pos u = q.front();
            q.pop();

            if (boundary(u, n))
                doors.push_back(u);

            for (auto &[v, w] : graph.at(u))
                if (visited.insert(v).second)
                    q.push(v);
        }

        if (doors.size() < 2)
            continue;

        std::sort(doors.begin(), doors.end());

        for (long s = 0; s + 1 < doors.size(); s++) {
            using State = pair<long, Pos>;

            priority_queue<State, vector<State>, std::greater<State>> pq;
            map<Pos, long> d;

            Pos src = doors[s];
            long remaining = doors.size() - s - 1;

            d[src] = 0;
            pq.push({0, src});

            while (!pq.empty()) {
                auto [du, u] = pq.top();
                pq.pop();

                if (du != d[u])
                    continue;

                if (boundary(u, n) && u > src) {
                    result[{src, u}] = du;

                    if (--remaining == 0)
                        break;
                }

                for (auto &[v, w] : graph.at(u)) {
                    long nd = du + w;
                    auto it = d.find(v);

                    if (it == d.end() || nd < it->second) {
                        d[v] = nd;
                        pq.push({nd, v});
                    }
                }
            }
        }
    }

    return result;
}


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
    static_assert(sizeof(long) >= 8, "64-bit long required");

    vector<string> lines;
    get_lines(lines, "inputs/12.txt");

    long silver = 0;

    map<char, Room> rooms;
    char current;

    for (auto &e : lines) {
        e.erase(e.find_last_not_of(" \t\r\n") + 1);

        if (e.empty())
            continue;

        if (e.substr(0, 4) == "Room") {
            current = e[e.find('"') + 1];
            rooms[current] = Room{};
        }
        else if (e[0] == '#' || e[0] == '.') {
            rooms[current].mundane.push_back(e);
        }
        else {
            rooms[current].recursive.push_back(e);
        }
    }

    map<char, Dist> prev;

    for (auto &[name, room] : rooms) {
        room.calculate_distances();
        prev[name] = std::move(room.dist);
    }

    long side  = rooms.at('T').mundane.size();
    long width = rooms.at('T').recursive.size();

    for (long depth = 1; depth <= 8; depth++) {
        map<char, Dist> next;

        for (auto &[name, room] : rooms)
            next[name] = expand(room, prev, side);

        side *= width;
        prev = std::move(next);
    }

    Dist final_dist = expand(rooms.at('T'), prev, side);
    side *= width;

    silver = -1;

    for (auto &[endpoints, w] : final_dist) {
        auto [a, b] = endpoints;

        if ((a.second == 0 && b.second == side-1) ||
            (b.second == 0 && a.second == side-1)) {
            if (silver == -1 || w < silver)
                silver = w;
        }
    }

    cout << silver << "\n";

    return 0;
}
