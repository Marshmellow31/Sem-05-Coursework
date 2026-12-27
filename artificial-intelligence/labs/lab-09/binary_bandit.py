"""Lab 9, Problem 2: epsilon-greedy agent on two binary bandits.

binaryBanditA / binaryBanditB follow the course MATLAB files:
each has two actions (1 or 2) and returns 1 (success) with a fixed but
unknown probability, otherwise 0.
    Bandit A: p = [0.1, 0.2]
    Bandit B: p = [0.8, 0.9]
"""
import numpy as np

SEED = 367
STEPS = 1000
RUNS = 2000
EPSILONS = [0.0, 0.01, 0.1, 0.2]


class BinaryBandit:
    def __init__(self, name, p, rng):
        self.name, self.p, self.rng = name, np.array(p), rng

    def __call__(self, action):              # action is 1 or 2
        return int(self.rng.random() < self.p[action - 1])


def epsilon_greedy(bandit, epsilon, steps, rng):
    """Sample-average epsilon-greedy agent (Sutton & Barto, Section 2.4)."""
    Q = np.zeros(2)          # estimated value of action 1 and action 2
    N = np.zeros(2)          # times each action was taken
    rewards = np.zeros(steps)
    actions = np.zeros(steps, dtype=int)
    for t in range(steps):
        if rng.random() < epsilon:
            a = int(rng.random() < 0.5)               # explore
        elif Q[0] == Q[1]:
            a = int(rng.random() < 0.5)               # exploit, random tie-break
        else:
            a = int(Q[1] > Q[0])                      # exploit
        r = bandit(a + 1)
        N[a] += 1
        Q[a] += (r - Q[a]) / N[a]                     # incremental mean
        rewards[t], actions[t] = r, a + 1
    return Q, N, rewards, actions


def main():
    rng = np.random.default_rng(SEED)
    bandits = [BinaryBandit("binaryBanditA", [0.1, 0.2], rng),
               BinaryBandit("binaryBanditB", [0.8, 0.9], rng)]
    print("Binary bandit with epsilon-greedy (sample-average estimates)")
    print(f"seed={SEED} steps={STEPS} runs averaged={RUNS}")
    curves = {}
    for bandit in bandits:
        best = int(np.argmax(bandit.p)) + 1
        print(f"\n--- {bandit.name}: true success probs {bandit.p.tolist()}"
              f" (best action = {best}) ---")
        Q, N, rew, _ = epsilon_greedy(bandit, 0.1, STEPS, rng)
        print(f"single run, eps=0.1: Q = [{Q[0]:.3f}, {Q[1]:.3f}]  "
              f"N = [{int(N[0])}, {int(N[1])}]  total reward = {int(rew.sum())}")
        print(f"{'epsilon':>8} {'avg reward':>11} {'% best action':>14} "
              f"{'% best (last 100)':>18}")
        for eps in EPSILONS:
            R = np.zeros(STEPS)
            opt = np.zeros(STEPS)
            for _ in range(RUNS):
                _, _, r, a = epsilon_greedy(bandit, eps, STEPS, rng)
                R += r
                opt += (a == best)
            R /= RUNS
            opt /= RUNS
            curves[(bandit.name, eps)] = (R, opt)
            print(f"{eps:>8.2f} {R.mean():>11.3f} {100*opt.mean():>13.1f}% "
                  f"{100*opt[-100:].mean():>17.1f}%")
        decision = "action 2" if best == 2 else "action 1"
        print(f"decision: choose {decision} (highest estimated value)")

    import matplotlib
    matplotlib.use("Agg")
    import matplotlib.pyplot as plt
    fig, axes = plt.subplots(1, 2, figsize=(11, 3.8))
    for ax, b in zip(axes, bandits):
        for eps in EPSILONS:
            ax.plot(100 * curves[(b.name, eps)][1], lw=1, label=f"eps={eps}")
        ax.set_title(f"{b.name} (p={b.p.tolist()})")
        ax.set_xlabel("step")
        ax.set_ylabel("% optimal action")
        ax.set_ylim(0, 100)
        ax.grid(alpha=.3)
        ax.legend(fontsize=8)
    fig.tight_layout()
    fig.savefig("results/binary_bandit.png", dpi=150)
    print("\nsaved plot: results/binary_bandit.png")


if __name__ == "__main__":
    main()
