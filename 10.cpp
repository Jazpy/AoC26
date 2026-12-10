#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <set>
#include <utility>
#include <map>
#include <deque>
#include <algorithm>
#include <unordered_set>
#include <queue>
#include <tuple>
#include <functional>


using std::cout;
using std::vector;
using std::string;
using std::pair;
using std::set;
using std::map;
using std::deque;
using std::unordered_set;


using Coord = pair<long, long>;


class Region
{
public:
    vector<Coord> robots;
    set<Coord>    paths;
    set<Coord>    shelters;
    vector<long>  shortest;


    vector<Coord> get_neighbors(Coord c)
    {
        vector<Coord> neighbors;
        long x = c.first, y = c.second;

        for (auto &p : vector<Coord>{{x + 1, y}, {x - 1, y}, {x, y + 1}, {x, y - 1}})
            if (paths.contains(p))
                neighbors.push_back(p);

        return neighbors;
    }


    long silver()
    {
        long ret = 0;

        for (auto &e : robots) {
            map<Coord, long> dists;
            deque<Coord>     q;
            dists[e] = 0;
            q.push_front(e);

            while (!q.empty()) {
                auto curr = q.front();
                q.pop_front();

                for (auto &n : get_neighbors(curr)) {
                    if (!dists.contains(n)) {
                        dists[n] = dists[curr] + 1;
                        q.push_back(n);
                    }
                }
            }

            long min_shelter = 100000000000;
            for (auto &e : shelters) {
                if (dists.contains(e) && dists[e] < min_shelter)
                    min_shelter = dists[e];
            }
            shortest.push_back(min_shelter);
        }

        for (auto &e : shortest)
            ret += e;
        return ret;
    }


    long gold()
    {
        unordered_set<string> cache;

        // {estimated total cost, heuristic, robot positions}
        using State = std::tuple<long, long, vector<Coord>>;

        std::priority_queue<State, vector<State>, std::greater<State>> q;

        vector<Coord> dirs = {{0, -1}, {0, 1}, {-1, 0}, {1, 0}};

        auto encode = [](const vector<Coord> &state) {
            string key;

            for (auto &e : state) {
                key += std::to_string(e.first)  + ",";
                key += std::to_string(e.second) + ",";
            }

            return key;
        };

        auto heuristic = [&](const vector<Coord> &state) {
            long ret = 0;

            for (auto &e : state) {
                long closest = 100000000000;

                for (auto &s : shelters) {
                    long dist = std::abs(e.first  - s.first) +
                                std::abs(e.second - s.second);

                    closest = std::min(closest, dist);
                }

                ret = std::max(ret, closest);
            }

            return ret;
        };

        long h = heuristic(robots);
        q.push({h, h, robots});

        while (!q.empty()) {
            auto [cost, h, curr] = q.top();
            q.pop();

            if (!cache.insert(encode(curr)).second)
                continue;

            long dist = cost - h;

            if (h == 0)
                return dist;

            for (auto &d : dirs) {
                auto next = curr;
                set<Coord> occupied(curr.begin(), curr.end());
                vector<int> order;

                for (int i = 0; i < curr.size(); i++)
                    order.push_back(i);

                std::sort(order.begin(), order.end(), [&](int a, int b) {
                    return curr[a].first * d.first + curr[a].second * d.second >
                        curr[b].first * d.first + curr[b].second * d.second;
                });

                for (auto &i : order) {
                    auto &e = next[i];

                    Coord n = {
                        e.first  + d.first,
                        e.second + d.second
                    };

                    if (paths.contains(n) && !occupied.contains(n)) {
                        occupied.erase(e);
                        occupied.insert(n);
                        e = n;
                    }
                }

                if (next == curr)
                    continue;

                string key = encode(next);

                if (!cache.contains(key)) {
                    long nh = heuristic(next);
                    q.push({dist + 1 + nh, nh, next});
                }
            }
        }

        return -1;
    }
};


void get_regions(vector<Region> &regions, string filename)
{
    string line;
    std::ifstream f(filename);

    Region region;
    int y = 0;

    while (std::getline(f, line)) {
        if (line.empty()) {
            if (y > 0) {
                regions.push_back(region);
                region = Region();
                y = 0;
            }
            continue;
        }

        for (int x = 0; x < line.size(); x++) {
            char c = line[x];

            if (c == '.' || c == '@' || c == 'S')
                region.paths.insert({x, y});
            if (c == '@')
                region.robots.push_back({x, y});
            if (c == 'S')
                region.shelters.insert({x, y});
        }

        ++y;
    }

    if (y > 0)
        regions.push_back(region);
}


int main()
{
    long silver = 1, gold = 1;

    vector<Region> regions;
    get_regions(regions, "inputs/10.txt");

    for (auto &region : regions) {
        silver *= region.silver();
        gold   *= region.gold();
    }

    cout << silver << "\n";
    cout << gold   << "\n";

    return 0;
}
