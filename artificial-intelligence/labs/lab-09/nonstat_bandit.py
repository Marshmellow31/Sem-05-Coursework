"""Lab 9, Problems 3 and 4: non-stationary 10-armed bandit.

Problem 3 - bandit_nonstat(action):
    all ten mean rewards start equal (0); on every time step each mean takes
    an independent random-walk step N(0, 0.01^2). The reward for an action is
    drawn from N(mean[action], 1).

Problem 4 - modified epsilon-greedy agent:
    the sample-average update  Q += (R - Q) / n  weights old rewards as much as
    new ones, so it cannot follow moving means. Replacing 1/n with a constant
    step size alpha gives an exponential recency-weighted average,
    which tracks the moving target (Sutton & Barto, Section 2.5).
"""
import numpy as np

SEED = 367
K = 10
STEPS = 10000
RUNS = 300
EPSILON = 0.1
ALPHA = 0.1
WALK_SD = 0.01

# ---------------- Problem 3: the bandit itself -------------------------------
_rng = np.random.default_rng(SEED)
_means = np.zeros(K)


def bandit_nonstat(action):
    """[value] = bandit_nonstat(action), action in 1..10.
    Returns a reward, then lets every mean take one random-walk step."""
    global _means
    value = _rng.normal(_means[action - 1], 1.0)
    _means = _means + _rng.normal(0.0, WALK_SD, K)
    return value


# ------------- same bandit, vectorised over many independent runs -----------
class NonStationaryBandits:
    def __init__(self, runs, rng):
        self.rng = rng
        self.means = np.zeros((runs, K))

    def pull(self, actions):
        rows = np.arange(len(actions))
        rewards = self.rng.normal(self.means[rows, actions], 1.0)
        optimal = actions == self.means.argmax(axis=1)
        self.means += self.rng.normal(0.0, WALK_SD, self.means.shape)
        return rewards, optimal


def run_agent(step_size, rng):
    """epsilon-greedy over RUNS bandits at once.
    step_size=None -> sample average (1/n); a float -> constant alpha."""
    bandits = NonStationaryBandits(RUNS, rng)
    Q = np.zeros((RUNS, K))
    N = np.zeros((RUNS, K))
    rows = np.arange(RUNS)
    avg_reward = np.zeros(STEPS)
    pct_optimal = np.zeros(STEPS)
    for t in range(STEPS):
        greedy = (Q + rng.random(Q.shape) * 1e-9).argmax(axis=1)  # random tie-break
        explore = rng.random(RUNS) < EPSILON
        a = np.where(explore, rng.integers(0, K, RUNS), greedy)
        r, opt = bandits.pull(a)
        N[rows, a] += 1
        alpha = 1.0 / N[rows, a] if step_size is None else step_size
        Q[rows, a] += alpha * (r - Q[rows, a])
        avg_reward[t] = r.mean()
        pct_optimal[t] = 100 * opt.mean()
    return avg_reward, pct_optimal


def main():
    print("Problem 3: bandit_nonstat demo (one bandit, first 5 pulls of arm 3)")
    print("rewards:", " ".join(f"{bandit_nonstat(3):+.3f}" for _ in range(5)))
    print("means after 5 steps:", np.round(_means, 3).tolist())
    for _ in range(10000 - 5):
        bandit_nonstat(1)
    print("means after 10000 steps:", np.round(_means, 2).tolist())
    print(f"best arm has changed to {int(_means.argmax()) + 1}; spread = "
          f"{_means.max() - _means.min():.2f}")

    print(f"\nProblem 4: epsilon-greedy on bandit_nonstat")
    print(f"epsilon={EPSILON} steps={STEPS} runs={RUNS} seed={SEED} walk sd={WALK_SD}")
    rng = np.random.default_rng(SEED + 1)
    agents = {"sample average (1/n)": run_agent(None, rng),
              f"constant alpha={ALPHA}": run_agent(ALPHA, rng)}
    print(f"\n{'agent':<22}{'window':>14}{'avg reward':>12}{'% optimal':>11}")
    for name, (R, P) in agents.items():
        for lo, hi in [(0, 1000), (4000, 5000), (9000, 10000)]:
            print(f"{name:<22}{f'{lo+1}-{hi}':>14}{R[lo:hi].mean():>12.3f}"
                  f"{P[lo:hi].mean():>10.1f}%")

    import matplotlib
    matplotlib.use("Agg")
    import matplotlib.pyplot as plt
    smooth = lambda x: np.convolve(x, np.ones(100) / 100, mode="valid")
    fig, axes = plt.subplots(1, 2, figsize=(11, 3.8))
    for name, (R, P) in agents.items():
        axes[0].plot(smooth(R), lw=1, label=name)
        axes[1].plot(smooth(P), lw=1, label=name)
    axes[0].set_ylabel("average reward")
    axes[1].set_ylabel("% optimal action")
    for ax in axes:
        ax.set_xlabel("step (100-step moving average)")
        ax.grid(alpha=.3)
        ax.legend(fontsize=8)
    fig.suptitle(f"Non-stationary 10-armed bandit, eps={EPSILON}, {RUNS} runs")
    fig.tight_layout()
    fig.savefig("results/nonstat_bandit.png", dpi=150)
    print("\nsaved plot: results/nonstat_bandit.png")


if __name__ == "__main__":
    main()
