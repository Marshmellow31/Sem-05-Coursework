"""Lab 10, Problem 1: value iteration on the 4x3 stochastic grid world.

Grid (column x, row y), as in Russell & Norvig Fig. 17.1:
    y=3  .  .  .  +1
    y=2  .  #  .  -1        # = wall at (2,2)
    y=1  S  .  .  .
        x=1 2  3  4
Actions Up/Down/Left/Right succeed with prob 0.8; with prob 0.1 each the agent
slips at right angles. Bumping into a wall or the edge leaves it in place.
Every non-terminal state gives reward r(s); terminals give +1 / -1.

Bellman optimality update (R&N eq. 17.6):
    U(s) = r(s) + gamma * max_a  sum_s' P(s'|s,a) U(s')
"""
import numpy as np

COLS, ROWS = 4, 3
WALL = (2, 2)
TERMINAL = {(4, 3): 1.0, (4, 2): -1.0}
ACTIONS = {"U": (0, 1), "D": (0, -1), "L": (-1, 0), "R": (1, 0)}
ARROW = {"U": "^", "D": "v", "L": "<", "R": ">"}
SIDES = {"U": "LR", "D": "LR", "L": "UD", "R": "UD"}
STATES = [(x, y) for y in range(1, ROWS + 1) for x in range(1, COLS + 1)
          if (x, y) != WALL]
THETA = 1e-6
MAX_ITER = 2000


def move(s, a):
    x, y = s[0] + ACTIONS[a][0], s[1] + ACTIONS[a][1]
    if not (1 <= x <= COLS and 1 <= y <= ROWS) or (x, y) == WALL:
        return s
    return (x, y)


def transitions(s, a):
    side1, side2 = SIDES[a]
    return [(0.8, move(s, a)), (0.1, move(s, side1)), (0.1, move(s, side2))]


def expected(U, s, a):
    return sum(p * U[s2] for p, s2 in transitions(s, a))


def value_iteration(r, gamma):
    U = {s: TERMINAL.get(s, 0.0) for s in STATES}
    for it in range(1, MAX_ITER + 1):
        delta, new = 0.0, dict(U)
        for s in STATES:
            if s in TERMINAL:
                continue
            new[s] = r + gamma * max(expected(U, s, a) for a in ACTIONS)
            delta = max(delta, abs(new[s] - U[s]))
        U = new
        if delta < THETA:
            return U, it, True
    return U, MAX_ITER, False


def greedy_policy(U):
    pi = {}
    for s in STATES:
        if s not in TERMINAL:
            best = max(expected(U, s, a) for a in ACTIONS)
            pi[s] = "".join(ARROW[a] for a in ACTIONS
                            if abs(expected(U, s, a) - best) < 1e-9)
    return pi


def show(U, pi):
    for y in range(ROWS, 0, -1):
        vals, acts = [], []
        for x in range(1, COLS + 1):
            s = (x, y)
            if s == WALL:
                vals.append(f"{'#####':>8}")
                acts.append(f"{'#':>5}")
            elif s in TERMINAL:
                vals.append(f"{TERMINAL[s]:>+8.3f}")
                acts.append(f"{'+1' if TERMINAL[s] > 0 else '-1':>5}")
            else:
                vals.append(f"{U[s]:>8.3f}")
                acts.append(f"{pi[s]:>5}")
        print(f"  y={y} " + "".join(vals) + "    |" + "".join(acts))


def solve(r, gamma=1.0):
    U, it, ok = value_iteration(r, gamma)
    if not ok:
        print(f"\nr(s) = {r:+.2f}, gamma = {gamma}: NO CONVERGENCE - after {it} "
              f"sweeps U(1,1) = {U[(1, 1)]:.1f} and still rising by {r} per sweep.")
        print("  The agent can avoid both exits forever, so U = +inf with gamma = 1."
              " Re-solving with gamma = 0.9:")
        return solve(r, 0.9)
    print(f"\nr(s) = {r:+.2f}, gamma = {gamma}: converged in {it} sweeps"
          f" (max change < {THETA})")
    print("        x=1     x=2     x=3     x=4         policy")
    show(U, greedy_policy(U))


def main():
    print("4x3 grid world, value iteration (P=0.8 intended, 0.1 each side)")
    print("multiple arrows in a cell = equally good actions (ties)")
    for r in [-0.04, -2.0, 0.1, 0.02, 1.0]:
        solve(r)


if __name__ == "__main__":
    main()
