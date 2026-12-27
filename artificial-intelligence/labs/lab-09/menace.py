"""Lab 9, Problem 1: MENACE (Matchbox Educable Noughts And Crosses Engine).

MENACE plays X and always moves first, as in Michie (1963).
  * One matchbox per board position where X is to move (positions that are
    rotations/reflections of each other share one box).
  * Each box holds coloured beads, one colour per empty square.
  * To move, MENACE draws a bead at random: more beads = more likely move.
  * After the game every box used is reinforced:
        win  -> add 3 beads of the colour played
        draw -> add 1 bead
        loss -> remove the bead that was played
"""
import random
from functools import lru_cache

SEED = 367
INITIAL_BEADS = {0: 4, 2: 3, 4: 2, 6: 1, 8: 1}  # stones on board -> beads
REWARD = {"win": 3, "draw": 1, "loss": -1}
LINES = [(0, 1, 2), (3, 4, 5), (6, 7, 8), (0, 3, 6),
         (1, 4, 7), (2, 5, 8), (0, 4, 8), (2, 4, 6)]

# The 8 symmetries of the square, written as index permutations of the board
#  0 1 2
#  3 4 5
#  6 7 8
ROT = (6, 3, 0, 7, 4, 1, 8, 5, 2)
FLIP = (2, 1, 0, 5, 4, 3, 8, 7, 6)


def _compose(p, q):
    return tuple(p[i] for i in q)


SYMMETRIES = []
_p = tuple(range(9))
for _ in range(4):
    SYMMETRIES.append(_p)
    SYMMETRIES.append(_compose(_p, FLIP))
    _p = _compose(_p, ROT)


def winner(board):
    for a, b, c in LINES:
        if board[a] != " " and board[a] == board[b] == board[c]:
            return board[a]
    return "draw" if " " not in board else None


# ---------- CRUCIAL PART 1: one box per position up to symmetry ----------
def canonical(board):
    """Return (canonical_board, permutation) so that
    canonical_board[i] == board[perm[i]]."""
    best = None
    for perm in SYMMETRIES:
        image = "".join(board[i] for i in perm)
        if best is None or image < best[0]:
            best = (image, perm)
    return best


class Menace:
    def __init__(self, rng):
        self.rng = rng
        self.boxes = {}           # canonical board -> {square: beads}

    def box(self, key):
        if key not in self.boxes:
            n_stones = 9 - key.count(" ")
            beads = INITIAL_BEADS[n_stones]
            # Only one bead per symmetric square, so equivalent moves
            # are not counted twice.
            squares = {}
            for sq in range(9):
                if key[sq] != " ":
                    continue
                child = canonical(key[:sq] + "X" + key[sq + 1:])[0]
                if child not in squares.values():
                    squares[sq] = child
            self.boxes[key] = {sq: beads for sq in squares}
        return self.boxes[key]

    # ---------- CRUCIAL PART 2: choose a move by drawing a bead ----------
    def move(self, board, history):
        key, perm = canonical(board)
        box = self.box(key)
        total = sum(box.values())
        if total == 0:                      # empty box: MENACE resigns
            return None
        pick = self.rng.randrange(total)
        for sq, beads in box.items():
            if pick < beads:
                break
            pick -= beads
        history.append((key, sq))
        return perm[sq]                     # map back to the real board

    # ---------- CRUCIAL PART 3: reinforcement after the game ----------
    def learn(self, history, result):
        for key, sq in history:
            box = self.boxes[key]
            box[sq] = max(0, box[sq] + REWARD[result])


def random_player(board, rng):
    return rng.choice([i for i in range(9) if board[i] == " "])


@lru_cache(maxsize=None)
def minimax(board, to_move):
    """Score for X (+1 win, 0 draw, -1 loss) with perfect play."""
    w = winner(board)
    if w == "X":
        return 1
    if w == "O":
        return -1
    if w == "draw":
        return 0
    nxt = "O" if to_move == "X" else "X"
    scores = [minimax(board[:i] + to_move + board[i + 1:], nxt)
              for i in range(9) if board[i] == " "]
    return max(scores) if to_move == "X" else min(scores)


def perfect_player(board, rng):
    moves = [i for i in range(9) if board[i] == " "]
    scores = {i: minimax(board[:i] + "O" + board[i + 1:], "X") for i in moves}
    best = min(scores.values())
    return rng.choice([i for i in moves if scores[i] == best])


def play(menace, opponent, rng):
    board, history = " " * 9, []
    while True:
        sq = menace.move(board, history)
        if sq is None:
            result = "loss"                 # resignation
            break
        board = board[:sq] + "X" + board[sq + 1:]
        w = winner(board)
        if w:
            result = "win" if w == "X" else "draw"
            break
        o = opponent(board, rng)
        board = board[:o] + "O" + board[o + 1:]
        w = winner(board)
        if w:
            result = "loss" if w == "O" else "draw"
            break
    menace.learn(history, result)
    return result


def count_boxes():
    """Distinct non-terminal positions with X to move (Michie used ~300)."""
    seen, frontier = set(), {" " * 9}
    while frontier:
        nxt = set()
        for b in frontier:
            if winner(b):
                continue
            seen.add(canonical(b)[0])
            for i in range(9):
                if b[i] != " ":
                    continue
                b1 = b[:i] + "X" + b[i + 1:]
                if winner(b1):
                    continue
                for j in range(9):
                    if b1[j] == " ":
                        nxt.add(b1[:j] + "O" + b1[j + 1:])
        frontier = nxt
    return len(seen)


def train(name, opponent, games, rng, block):
    menace = Menace(rng)
    print(f"\n=== MENACE (X) vs {name} opponent, {games} games ===")
    print(f"{'games':>7} {'win%':>6} {'draw%':>6} {'loss%':>6}   (last {block} games)")
    tally = {"win": 0, "draw": 0, "loss": 0}
    curve = []
    score = 0
    for g in range(1, games + 1):
        r = play(menace, opponent, rng)
        tally[r] += 1
        score += REWARD[r]
        curve.append(score)
        if g % block == 0:
            print(f"{g:>7} {100*tally['win']/block:>6.1f} "
                  f"{100*tally['draw']/block:>6.1f} {100*tally['loss']/block:>6.1f}")
            tally = {"win": 0, "draw": 0, "loss": 0}
    print(f"matchboxes actually used: {len(menace.boxes)}")
    first = menace.boxes[" " * 9]
    names = {0: "corner", 1: "edge", 4: "centre"}
    print("beads in first-move box:",
          ", ".join(f"{names[s]}={b}" for s, b in first.items()))
    return curve


def main():
    rng = random.Random(SEED)
    print("MENACE - Matchbox Educable Noughts And Crosses Engine")
    print(f"seed={SEED}  initial beads by move: 1st=4 3rd=3 5th=2 7th=1 9th=1")
    print(f"reinforcement: win +3, draw +1, loss -1")
    print(f"possible matchboxes (X to move, up to symmetry): {count_boxes()}")
    curves = {
        "random": train("random", random_player, 3000, rng, 300),
        "perfect": train("perfect (minimax)", perfect_player, 600, rng, 60),
    }
    try:
        import matplotlib
        matplotlib.use("Agg")
        import matplotlib.pyplot as plt
        fig, axes = plt.subplots(1, 2, figsize=(11, 3.8))
        for ax, (name, c) in zip(axes, curves.items()):
            ax.plot(c, lw=1.2)
            ax.set_title(f"MENACE vs {name} opponent")
            ax.set_xlabel("games played")
            ax.set_ylabel("cumulative bead change (+3/+1/-1)")
            ax.grid(alpha=.3)
        fig.tight_layout()
        fig.savefig("results/menace_learning.png", dpi=150)
        print("\nsaved plot: results/menace_learning.png")
    except ImportError:
        pass


if __name__ == "__main__":
    main()
