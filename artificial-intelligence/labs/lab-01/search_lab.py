#!/usr/bin/env python3
"""CS367 Lab 1 - comparison of uninformed and informed search methods."""
from __future__ import annotations

import argparse
import heapq
import itertools
from collections import deque
from dataclasses import dataclass
from typing import Callable, Hashable, Iterable

State = Hashable

@dataclass
class Node:
    state: State
    parent: "Node | None" = None
    action: str = ""
    cost: int = 0
    depth: int = 0

def route(node: Node) -> list[str]:
    result = []
    while node.parent is not None:
        result.append(node.action)
        node = node.parent
    return result[::-1]

def graph_search(start, goal, successors, heuristic, method, limit=30):
    """Return solution node plus number expanded and maximum frontier size."""
    root = Node(start)
    expanded = 0
    max_frontier = 1
    counter = itertools.count()

    if method == "bfs":
        frontier = deque([root]); seen = {start}
        while frontier:
            node = frontier.popleft(); expanded += 1
            if node.state == goal: return node, expanded, max_frontier
            for action, state in successors(node.state):
                if state not in seen:
                    seen.add(state); frontier.append(Node(state, node, action, node.cost + 1, node.depth + 1))
            max_frontier = max(max_frontier, len(frontier))

    elif method == "dfs":
        frontier = [root]; seen = set()
        while frontier:
            node = frontier.pop()
            if node.state in seen: continue
            seen.add(node.state); expanded += 1
            if node.state == goal: return node, expanded, max_frontier
            children = [Node(s, node, a, node.cost + 1, node.depth + 1) for a, s in successors(node.state) if s not in seen]
            frontier.extend(reversed(children))
            max_frontier = max(max_frontier, len(frontier))

    elif method in {"ucs", "greedy", "astar"}:
        frontier = []; heapq.heappush(frontier, (0, next(counter), root)); best = {start: 0}
        while frontier:
            _, _, node = heapq.heappop(frontier)
            if node.cost != best.get(node.state): continue
            expanded += 1
            if node.state == goal: return node, expanded, max_frontier
            for action, state in successors(node.state):
                cost = node.cost + 1
                if cost < best.get(state, float("inf")):
                    best[state] = cost
                    child = Node(state, node, action, cost, node.depth + 1)
                    priority = cost if method == "ucs" else heuristic(state) if method == "greedy" else cost + heuristic(state)
                    heapq.heappush(frontier, (priority, next(counter), child))
            max_frontier = max(max_frontier, len(frontier))

    elif method == "dls":
        def visit(node, path):
            nonlocal expanded, max_frontier
            expanded += 1; max_frontier = max(max_frontier, len(path))
            if node.state == goal: return node
            if node.depth == limit: return None
            for action, state in successors(node.state):
                if state not in path:
                    found = visit(Node(state, node, action, node.cost + 1, node.depth + 1), path | {state})
                    if found: return found
            return None
        found = visit(root, {start})
        return found, expanded, max_frontier

    elif method == "iddfs":
        total_expanded = 0; overall_frontier = 1
        for depth in range(limit + 1):
            found, count, fringe = graph_search(start, goal, successors, heuristic, "dls", depth)
            total_expanded += count; overall_frontier = max(overall_frontier, fringe)
            if found: return found, total_expanded, overall_frontier
        return None, total_expanded, overall_frontier
    return None, expanded, max_frontier

GOAL_8 = (1, 2, 3, 4, 5, 6, 7, 8, 0)
START_8 = (1, 2, 3, 4, 0, 6, 7, 5, 8)
GOAL_POS = {value: divmod(i, 3) for i, value in enumerate(GOAL_8)}
def eight_successors(state):
    blank = state.index(0); row, col = divmod(blank, 3)
    for name, dr, dc in (("Up", -1, 0), ("Down", 1, 0), ("Left", 0, -1), ("Right", 0, 1)):
        nr, nc = row + dr, col + dc
        if 0 <= nr < 3 and 0 <= nc < 3:
            other = nr * 3 + nc; child = list(state)
            child[blank], child[other] = child[other], child[blank]
            yield name, tuple(child)
def misplaced(state): return sum(x != 0 and x != y for x, y in zip(state, GOAL_8))
def manhattan(state):
    return sum(abs(i // 3 - GOAL_POS[v][0]) + abs(i % 3 - GOAL_POS[v][1]) for i, v in enumerate(state) if v)

START_MC, GOAL_MC = (3, 3, 0), (0, 0, 1) # missionaries, cannibals, boat side (0=left)
MOVES = ((2, 0), (0, 2), (1, 1), (1, 0), (0, 1))
def safe(m, c): return 0 <= m <= 3 and 0 <= c <= 3 and (m == 0 or m >= c) and (m == 3 or 3 - m >= 3 - c)
def mc_successors(state):
    m, c, boat = state; sign = -1 if boat == 0 else 1
    for dm, dc in MOVES:
        nm, nc = m + sign * dm, c + sign * dc
        if safe(nm, nc):
            direction = "L->R" if boat == 0 else "R->L"
            yield f"{dm}M {dc}C {direction}", (nm, nc, 1 - boat)
def mc_heuristic(state): return state[0] + state[1]

METHODS = [("dfs", "DFS"), ("bfs", "BFS"), ("ucs", "UCS"), ("dls", "DLS (limit 20)"), ("iddfs", "IDDFS"), ("greedy", "Greedy Best-First"), ("astar", "A*")]
def run_problem(name, start, goal, successors, heuristic):
    print("=" * 78); print(name); print("=" * 78)
    print(f"{'Method':<20} {'Solved':<8} {'Depth':<7} {'Expanded':<10} {'Max fringe':<11} Path")
    print("-" * 78)
    for key, label in METHODS:
        solution, expanded, fringe = graph_search(start, goal, successors, heuristic, key, 20)
        if solution:
            path = " -> ".join(route(solution))
            print(f"{label:<20} {'Yes':<8} {solution.depth:<7} {expanded:<10} {fringe:<11} {path}")
        else:
            print(f"{label:<20} {'No':<8} {'-':<7} {expanded:<10} {fringe:<11} depth bound reached")
    print()

if __name__ == "__main__":
    parser = argparse.ArgumentParser(); parser.add_argument("--problem", choices=("eight", "mc", "all"), default="all")
    selected = parser.parse_args().problem
    if selected in ("eight", "all"):
        run_problem("8-Puzzle: start [1 2 3 / 4 _ 6 / 7 5 8]", START_8, GOAL_8, eight_successors, manhattan)
    if selected in ("mc", "all"):
        run_problem("Missionaries & Cannibals: (3M, 3C, boat left)", START_MC, GOAL_MC, mc_successors, mc_heuristic)
