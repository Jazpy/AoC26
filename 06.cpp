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
#include <sstream>
#include <queue>


using std::cout;
using std::vector;
using std::string;
using std::map;
using std::pair;
using std::unordered_set;
using std::queue;


struct Node
{
    vector<long>      ns;
    map<long, size_t> ds;
    long              ecc, x, y;
};


void get_lines(vector<string> &lines, string filename)
{
    string         line;
    std::ifstream  f(filename);

    while (std::getline(f, line))
        if (line.size() > 0)
            lines.push_back(line);
}


long bfs(map<long, Node> &nodes)
{
    long min_ecc = 10000000, ret = 0;
    for (auto &[id, node] : nodes) {
        long ecc = 0;
        std::queue<long> q;

        node.ds.clear();
        node.ds[id] = 0;
        q.push(id);

        while (!q.empty()) {
            long curr = q.front();
            q.pop();

            size_t dist = node.ds[curr];
            if (dist > ecc)
                ecc = dist;

            for (long neighbor : nodes[curr].ns) {
                if (node.ds.contains(neighbor))
                    continue;

                node.ds[neighbor] = dist + 1;
                q.push(neighbor);
            }
        }

        if (ecc < min_ecc) {
            min_ecc = ecc;
            ret = id;
        }
    }

    return ret;
}


string solve_gold(map<long, Node> &nodes)
{
    long grid_width  = nodes[1547].ds[520];
    long grid_height = nodes[1547].ds[123];
    long xmin = 47 - (grid_width  + 63 - 49) / 2;
    long ymin = 30 - (grid_height + 31 - 63) / 2;
    long gold_x = xmin + (grid_width  + nodes[2026].ds[1547] - nodes[2026].ds[520])  / 2;
    long gold_y = ymin + (grid_height + nodes[2026].ds[123]  - nodes[2026].ds[1547]) / 2;

    return std::to_string(gold_x) + "," + std::to_string(gold_y);
}


int main()
{
    vector<string> lines;
    get_lines(lines, "inputs/06.txt");

    long silver = 0;
    map<long, Node> nodes;

    for (auto &e : lines) {
        size_t pos = e.find('-');
        long id = std::stol(e.substr(0, pos));

        std::stringstream ss(e.substr(pos + 1));
        string token;

        while (std::getline(ss, token, ',')) {
            long other = std::stol(token);

            nodes[id].ns.push_back(other);
            nodes[other].ns.push_back(id);
        }
    }

    silver = bfs(nodes);

    /* Find corners, clockwise tl = 1547, 520, 1321, 123
    for (auto &[id, node] : nodes) {
        if (node.ns.size() > 2)
            continue;

        cout << "Node " << id << ": ";
        for (long target : {1315L, 1L, 2L, 3L})
            cout << target << "=" << node.ds[target] << " ";

        cout << "\n";
    }
    */

    cout << silver << "\n" << solve_gold(nodes) << "\n";

    return 0;
}
