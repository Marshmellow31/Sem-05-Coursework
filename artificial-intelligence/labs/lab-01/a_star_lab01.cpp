// CS367 Lab 1: A* Search for the 8-puzzle and Missionaries & Cannibals.
#include <algorithm>
#include <cmath>
#include <functional>
#include <iostream>
#include <map>
#include <queue>
#include <string>
#include <vector>
using namespace std;

struct Node {
    string state;
    string move;
    int g;          // Cost from the start state
    int parent;     // Index of the previous node
};

struct QueueItem {
    int f;
    int nodeIndex;
    bool operator>(const QueueItem& other) const { return f > other.f; }
};

using NextStates = function<vector<pair<string, string>>(const string&)>;
using Heuristic = function<int(const string&)>;

// A* always expands the state with the smallest f = g + h.
vector<Node> aStar(const string& start, const string& goal,
                   NextStates nextStates, Heuristic h, int& goalIndex) {
    vector<Node> nodes = {{start, "", 0, -1}};
    priority_queue<QueueItem, vector<QueueItem>, greater<QueueItem>> open;
    map<string, int> bestCost;

    open.push({h(start), 0});
    bestCost[start] = 0;

    while (!open.empty()) {
        int index = open.top().nodeIndex;
        open.pop();
        Node current = nodes[index];

        // Ignore an old queue entry if a cheaper path is already known.
        if (current.g != bestCost[current.state]) continue;
        if (current.state == goal) {
            goalIndex = index;
            return nodes;
        }

        for (auto [move, next] : nextStates(current.state)) {
            int newCost = current.g + 1;
            if (!bestCost.count(next) || newCost < bestCost[next]) {
                bestCost[next] = newCost;
                nodes.push_back({next, move, newCost, index});
                int child = nodes.size() - 1;
                open.push({newCost + h(next), child});
            }
        }
    }

    goalIndex = -1;
    return nodes;
}

vector<pair<string, string>> puzzleMoves(const string& state) {
    vector<pair<string, string>> answer;
    int blank = state.find('0');
    int row = blank / 3, col = blank % 3;
    vector<string> name = {"Up", "Down", "Left", "Right"};
    int dr[] = {-1, 1, 0, 0};
    int dc[] = {0, 0, -1, 1};

    for (int i = 0; i < 4; i++) {
        int newRow = row + dr[i], newCol = col + dc[i];
        if (newRow >= 0 && newRow < 3 && newCol >= 0 && newCol < 3) {
            string next = state;
            swap(next[blank], next[newRow * 3 + newCol]);
            answer.push_back({name[i], next});
        }
    }
    return answer;
}

int manhattanDistance(const string& state) {
    int distance = 0;
    for (int i = 0; i < 9; i++) {
        if (state[i] == '0') continue;
        int goalPosition = state[i] - '1';
        distance += abs(i / 3 - goalPosition / 3)
                  + abs(i % 3 - goalPosition % 3);
    }
    return distance;
}

bool safe(int missionaries, int cannibals) {
    if (missionaries < 0 || missionaries > 3 ||
        cannibals < 0 || cannibals > 3) return false;
    bool leftSafe = missionaries == 0 || missionaries >= cannibals;
    int rightM = 3 - missionaries, rightC = 3 - cannibals;
    bool rightSafe = rightM == 0 || rightM >= rightC;
    return leftSafe && rightSafe;
}

vector<pair<string, string>> riverMoves(const string& state) {
    vector<pair<string, string>> answer;
    int m = state[0] - '0', c = state[1] - '0';
    int boat = state[2] - '0';       // 0 = left, 1 = right
    int direction = boat == 0 ? -1 : 1;
    vector<pair<int, int>> passengers = {{2,0}, {0,2}, {1,1}, {1,0}, {0,1}};

    for (auto [moveM, moveC] : passengers) {
        int newM = m + direction * moveM;
        int newC = c + direction * moveC;
        if (safe(newM, newC)) {
            string move = to_string(moveM) + "M " + to_string(moveC) + "C "
                        + (boat == 0 ? "L->R" : "R->L");
            string next = to_string(newM) + to_string(newC)
                        + to_string(1 - boat);
            answer.push_back({move, next});
        }
    }
    return answer;
}

// At most two people cross in one forward trip, so this is a lower bound.
int peopleHeuristic(const string& state) {
    int peopleOnLeft = (state[0] - '0') + (state[1] - '0');
    return (peopleOnLeft + 1) / 2;
}

void printSolution(const string& title, const string& start, const string& goal,
                   NextStates nextStates, Heuristic h) {
    int goalIndex;
    vector<Node> nodes = aStar(start, goal, nextStates, h, goalIndex);
    cout << title << "\n";
    if (goalIndex == -1) {
        cout << "No solution found.\n\n";
        return;
    }

    vector<string> moves;
    for (int i = goalIndex; nodes[i].parent != -1; i = nodes[i].parent)
        moves.push_back(nodes[i].move);
    reverse(moves.begin(), moves.end());

    cout << "Solution cost: " << moves.size() << "\n";
    cout << "Moves:\n";
    for (int i = 0; i < (int)moves.size(); i++)
        cout << "  " << i + 1 << ". " << moves[i] << "\n";
    cout << "\n\n";
}

int main() {
    printSolution("8-PUZZLE USING A*", "123406758", "123456780",
                  puzzleMoves, manhattanDistance);
    printSolution("MISSIONARIES AND CANNIBALS USING A*", "330", "001",
                  riverMoves, peopleHeuristic);
    return 0;
}
