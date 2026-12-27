// CS367 Lab 3: Minimax, Alpha-Beta pruning and Max-N.
#include <algorithm>
#include <climits>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <string>
#include <vector>
using namespace std;

struct Activity {
    string name;
    int hours;
    vector<int> utility; // Utility for A, B and C.
};

struct State {
    int timeLeft;
    vector<bool> used;
    vector<int> path;
};

struct Answer {
    int value;
    vector<int> path;
};

struct VectorAnswer {
    vector<int> value;
    vector<int> path;
};

struct Count {
    int generated = 0;
    int evaluated = 0;
    int pruned = 0;
};

vector<Activity> activities = {
    {"Coding Assignment", 3, {9, 2, 6}},
    {"Exam Preparation", 3, {10, 3, 7}},
    {"Research Work", 2, {8, 4, 9}},
    {"Sleep", 3, {3, 9, 6}},
    {"Cooking", 2, {6, 7, 8}},
    {"Eat Outside", 2, {5, 9, 8}},
    {"Watch Movie", 3, {4, 10, 7}},
    {"Play Games", 2, {3, 10, 9}}
};

bool terminal(const State& state) {
    for (int i = 0; i < (int)activities.size(); i++) {
        if (!state.used[i] && activities[i].hours <= state.timeLeft) return false;
    }
    return true;
}

int utilityAB(const State& state) {
    int totalA = 0, totalB = 0;
    for (int choice : state.path) {
        totalA += activities[choice].utility[0];
        totalB += activities[choice].utility[1];
    }
    return totalA - totalB;
}

vector<int> utilityAll(const State& state, int players) {
    vector<int> total(players, 0);
    for (int choice : state.path) {
        for (int player = 0; player < players; player++)
            total[player] += activities[choice].utility[player];
    }
    return total;
}

State choose(const State& state, int activity) {
    State next = state;
    next.timeLeft -= activities[activity].hours;
    next.used[activity] = true;
    next.path.push_back(activity);
    return next;
}

vector<int> legalActions(const State& state) {
    vector<int> legal;
    for (int i = 0; i < (int)activities.size(); i++) {
        if (!state.used[i] && activities[i].hours <= state.timeLeft)
            legal.push_back(i);
    }
    return legal;
}

Answer minimax(const State& state, bool isMax, Count& count) {
    count.generated++;
    if (terminal(state)) {
        count.evaluated++;
        return {utilityAB(state), state.path};
    }

    Answer best;
    best.value = isMax ? INT_MIN : INT_MAX;
    for (int action : legalActions(state)) {
        Answer child = minimax(choose(state, action), !isMax, count);
        if ((isMax && child.value > best.value) ||
            (!isMax && child.value < best.value)) {
            best = child;
        }
    }
    return best;
}

vector<int> orderedActions(const State& state, bool isMax, int orderType) {
    vector<int> legal = legalActions(state);
    if (orderType == 0) return legal; // Original order.

    sort(legal.begin(), legal.end(), [=](int x, int y) {
        int scoreX = activities[x].utility[0] - activities[x].utility[1];
        int scoreY = activities[y].utility[0] - activities[y].utility[1];
        bool descending = (orderType == 1) ? isMax : !isMax;
        return descending ? scoreX > scoreY : scoreX < scoreY;
    });
    return legal;
}

string pathText(const vector<int>& path) {
    string text;
    for (int i = 0; i < (int)path.size(); i++) {
        if (i > 0) text += " -> ";
        text += activities[path[i]].name;
    }
    return text;
}

Answer alphaBeta(const State& state, bool isMax, int alpha, int beta,
                 int orderType, bool showPruning, Count& count) {
    count.generated++;
    if (terminal(state)) {
        count.evaluated++;
        return {utilityAB(state), state.path};
    }

    Answer best;
    best.value = isMax ? INT_MIN : INT_MAX;
    vector<int> legal = orderedActions(state, isMax, orderType);

    for (int i = 0; i < (int)legal.size(); i++) {
        Answer child = alphaBeta(choose(state, legal[i]), !isMax, alpha, beta,
                                 orderType, showPruning, count);
        if ((isMax && child.value > best.value) ||
            (!isMax && child.value < best.value)) {
            best = child;
        }

        if (isMax) alpha = max(alpha, best.value);
        else beta = min(beta, best.value);

        if (alpha >= beta) {
            for (int j = i + 1; j < (int)legal.size(); j++) {
                count.pruned++;
                if (showPruning) {
                    vector<int> skipped = state.path;
                    skipped.push_back(legal[j]);
                    cout << "  Pruned: " << pathText(skipped)
                         << "  (alpha=" << alpha << ", beta=" << beta << ")\n";
                }
            }
            break;
        }
    }
    return best;
}

VectorAnswer maxN(const State& state, int player, int players, Count& count) {
    count.generated++;
    if (terminal(state)) {
        count.evaluated++;
        return {utilityAll(state, players), state.path};
    }

    VectorAnswer best;
    bool firstChild = true;
    for (int action : legalActions(state)) {
        VectorAnswer child = maxN(choose(state, action), (player + 1) % players,
                                  players, count);
        if (firstChild || child.value[player] > best.value[player]) {
            best = child;
            firstChild = false;
        }
    }
    return best;
}

void printActivities() {
    cout << "ACTIVITY MODEL (Sunday time available = 8 hours)\n";
    cout << left << setw(22) << "Activity" << setw(7) << "Hours"
         << setw(6) << "A" << setw(6) << "B" << "C\n";
    for (const Activity& activity : activities) {
        cout << left << setw(22) << activity.name << setw(7) << activity.hours
             << setw(6) << activity.utility[0] << setw(6) << activity.utility[1]
             << activity.utility[2] << "\n";
    }
}

void printComparison(const string& name, const Answer& answer, const Count& count) {
    cout << left << setw(18) << name << right << setw(10) << count.generated
         << setw(11) << count.evaluated << setw(9) << count.pruned << "\n";
    cout << "  Path: " << pathText(answer.path) << "\n";
    cout << "  Final utility U = A - B = " << answer.value << "\n";
}

int main() {
    State start{8, vector<bool>(activities.size(), false), {}};
    printActivities();

    cout << "\nMINIMAX AND ALPHA-BETA\n";
    Count minimaxCount;
    Answer minimaxAnswer = minimax(start, true, minimaxCount);

    cout << "\nBranches pruned with original ordering:\n";
    Count alphaCount;
    Answer alphaAnswer = alphaBeta(start, true, INT_MIN, INT_MAX,
                                   0, true, alphaCount);

    cout << "\nAlgorithm          Generated  Evaluated   Pruned\n";
    printComparison("Minimax", minimaxAnswer, minimaxCount);
    printComparison("Alpha-Beta", alphaAnswer, alphaCount);
    cout << "  Same decision: "
         << ((minimaxAnswer.path == alphaAnswer.path &&
              minimaxAnswer.value == alphaAnswer.value) ? "Yes" : "No") << "\n";

    cout << "\nMOVE ORDERING COMPARISON\n";
    cout << left << setw(18) << "Ordering" << right << setw(10) << "Generated"
         << setw(11) << "Evaluated" << setw(9) << "Pruned" << "\n";
    vector<string> orderNames = {"Original", "Good", "Poor"};
    for (int order = 0; order < 3; order++) {
        Count count;
        Answer answer = alphaBeta(start, true, INT_MIN, INT_MAX,
                                  order, false, count);
        cout << left << setw(18) << orderNames[order] << right
             << setw(10) << count.generated << setw(11) << count.evaluated
             << setw(9) << count.pruned << "\n";
    }

    cout << "\nMAX-N FOR THREE ROOMMATES (A -> B -> C -> A)\n";
    Count maxNCount;
    VectorAnswer maxNAnswer = maxN(start, 0, 3, maxNCount);
    cout << "Selected path: " << pathText(maxNAnswer.path) << "\n";
    cout << "Utility vector: (";
    for (int i = 0; i < (int)maxNAnswer.value.size(); i++) {
        if (i > 0) cout << ", ";
        cout << maxNAnswer.value[i];
    }
    cout << ")\n";
    cout << "Nodes generated: " << maxNCount.generated
         << ", terminal nodes evaluated: " << maxNCount.evaluated << "\n";
    cout << "The same maxN function works for N players when each activity has N utilities.\n";
    return 0;
}
