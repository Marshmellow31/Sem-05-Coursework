// CS367 Lab 1: Six search methods for 8-puzzle and Missionaries & Cannibals.
#include <algorithm>
#include <functional>
#include <iomanip>
#include <iostream>
#include <map>
#include <queue>
#include <set>
#include <string>
#include <tuple>
#include <vector>
using namespace std;

struct Node { string state, action; int parent, cost, depth; };
struct Result { bool found; vector<Node> nodes; int goal, expanded, maxFrontier; };
using Next = function<vector<pair<string,string>>(const string&)>;
using Heuristic = function<int(const string&)>;

vector<string> getPath(const vector<Node>& nodes, int id) {
    vector<string> path;
    while (nodes[id].parent != -1) { path.push_back(nodes[id].action); id = nodes[id].parent; }
    reverse(path.begin(), path.end()); return path;
}

Result search(const string& start, const string& goal, Next next, Heuristic h, const string& method, int limit = 20) {
    vector<Node> nodes = {{start, "", -1, 0, 0}};
    int expanded = 0, maxFrontier = 1;
    auto add = [&](const string& s, const string& a, int p) {
        nodes.push_back({s, a, p, nodes[p].cost + 1, nodes[p].depth + 1}); return (int)nodes.size() - 1;
    };
    if (method == "BFS" || method == "DFS") {
        deque<int> fringe = {0}; set<string> seen;
        if (method == "BFS") seen.insert(start);
        while (!fringe.empty()) {
            int id = method == "BFS" ? fringe.front() : fringe.back();
            if (method == "BFS") fringe.pop_front(); else fringe.pop_back();
            if (method == "DFS" && !seen.insert(nodes[id].state).second) continue;
            expanded++;
            if (nodes[id].state == goal) return {true, nodes, id, expanded, maxFrontier};
            auto children = next(nodes[id].state);
            if (method == "DFS") reverse(children.begin(), children.end());
            for (auto [action, state] : children)
                if (!seen.count(state)) { if (method == "BFS") seen.insert(state); fringe.push_back(add(state, action, id)); }
            maxFrontier = max(maxFrontier, (int)fringe.size());
        }
    } else if (method == "UCS" || method == "Greedy") {
        using Item = tuple<int,int,int>; priority_queue<Item, vector<Item>, greater<Item>> fringe;
        map<string,int> best; best[start] = 0; int order = 0;
        fringe.push({0, order++, 0});
        while (!fringe.empty()) {
            auto [priority, ignored, id] = fringe.top(); fringe.pop();
            if (nodes[id].cost != best[nodes[id].state]) continue;
            expanded++;
            if (nodes[id].state == goal) return {true, nodes, id, expanded, maxFrontier};
            for (auto [action, state] : next(nodes[id].state)) {
                int cost = nodes[id].cost + 1;
                if (!best.count(state) || cost < best[state]) {
                    best[state] = cost; int child = add(state, action, id);
                    fringe.push({method == "UCS" ? cost : h(state), order++, child});
                }
            }
            maxFrontier = max(maxFrontier, (int)fringe.size());
        }
    } else if (method == "DLS") {
        function<int(int,set<string>&)> visit = [&](int id, set<string>& path) -> int {
            expanded++; maxFrontier = max(maxFrontier, (int)path.size());
            if (nodes[id].state == goal) return id;
            if (nodes[id].depth == limit) return -1;
            for (auto [action, state] : next(nodes[id].state)) if (!path.count(state)) {
                int child = add(state, action, id); path.insert(state); int answer = visit(child, path); path.erase(state);
                if (answer != -1) return answer;
            }
            return -1;
        };
        set<string> path = {start}; int answer = visit(0, path);
        return {answer != -1, nodes, answer, expanded, maxFrontier};
    } else { // IDDFS repeatedly calls depth-limited search.
        int allExpanded = 0, biggest = 1;
        for (int depth = 0; depth <= limit; depth++) {
            Result r = search(start, goal, next, h, "DLS", depth);
            allExpanded += r.expanded; biggest = max(biggest, r.maxFrontier);
            if (r.found) { r.expanded = allExpanded; r.maxFrontier = biggest; return r; }
        }
        return {false, nodes, -1, allExpanded, biggest};
    }
    return {false, nodes, -1, expanded, maxFrontier};
}

vector<pair<string,string>> puzzleNext(const string& s) {
    vector<pair<string,string>> out; int blank = s.find('0'), r = blank / 3, c = blank % 3;
    for (auto [name, dr, dc] : vector<tuple<string,int,int>>{{"Up",-1,0},{"Down",1,0},{"Left",0,-1},{"Right",0,1}}) {
        int nr = r + dr, nc = c + dc;
        if (nr >= 0 && nr < 3 && nc >= 0 && nc < 3) { string t = s; swap(t[blank], t[nr * 3 + nc]); out.push_back({name, t}); }
    }
    return out;
}
int manhattan(const string& s) {
    int total = 0; for (int i = 0; i < 9; i++) if (s[i] != '0') { int goal = s[i] - '1'; total += abs(i/3-goal/3) + abs(i%3-goal%3); } return total;
}
bool safe(int m, int c) { return m >= 0 && m <= 3 && c >= 0 && c <= 3 && (m == 0 || m >= c) && (m == 3 || 3-m >= 3-c); }
vector<pair<string,string>> mcNext(const string& s) {
    int m=s[0]-'0', c=s[1]-'0', boat=s[2]-'0', sign = boat == 0 ? -1 : 1; vector<pair<string,string>> out;
    for (auto [dm,dc] : vector<pair<int,int>>{{2,0},{0,2},{1,1},{1,0},{0,1}}) {
        int nm=m+sign*dm, nc=c+sign*dc; if (safe(nm,nc)) out.push_back({to_string(dm)+"M "+to_string(dc)+"C "+(boat==0?"L->R":"R->L"), string()+char('0'+nm)+char('0'+nc)+char('0'+1-boat)});
    }
    return out;
}
int peopleLeft(const string& s) { return (s[0]-'0') + (s[1]-'0'); }

void run(const string& title, const string& start, const string& goal, Next next, Heuristic h) {
    vector<string> methods = {"DFS", "BFS", "UCS", "DLS", "IDDFS", "Greedy"};
    cout << string(76, '=') << "\n" << title << "\n" << string(76, '=') << "\n";
    cout << left << setw(17) << "Method" << setw(8) << "Solved" << setw(7) << "Depth" << setw(10) << "Expanded" << setw(11) << "Max fringe" << "Path\n" << string(76, '-') << "\n";
    for (const string& method : methods) {
        Result r = search(start, goal, next, h, method);
        cout << left << setw(17) << (method == "DLS" ? "DLS (limit 20)" : method) << setw(8) << (r.found ? "Yes" : "No");
        if (!r.found) { cout << "-\n"; continue; }
        cout << setw(7) << r.nodes[r.goal].depth << setw(10) << r.expanded << setw(11) << r.maxFrontier;
        auto path = getPath(r.nodes, r.goal); for (int i = 0; i < (int)path.size(); i++) cout << (i ? " -> " : "") << path[i]; cout << "\n";
    }
    cout << "\n";
}
int main() {
    run("8-Puzzle: start [1 2 3 / 4 _ 6 / 7 5 8]", "123406758", "123456780", puzzleNext, manhattan);
    run("Missionaries & Cannibals: (3M, 3C, boat left)", "330", "001", mcNext, peopleLeft);
}
