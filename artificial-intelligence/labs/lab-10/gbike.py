"""Lab 10, Problems 2 and 3: Gbike bicycle rental solved by policy iteration.

MDP formulation (continuing, gamma = 0.9, one time step = one day)
  state  s = (n1, n2): bikes at location 1 and 2 at the end of the day, 0..20
  action a in -5..5 : net bikes moved overnight, a > 0 means 1 -> 2
                       (feasible only if a <= n1 and -a <= n2)
  after moving: m1 = min(n1 - a, 20), m2 = min(n2 + a, 20)
  next day   : requests ~ Poisson(3), Poisson(4); returns ~ Poisson(3), Poisson(2)
               rented_i = min(requests_i, m_i), earning INR 10 each;
               returned bikes are added at the end of the day (usable tomorrow),
               then capped at 20.
  reward     : 10 * (rented_1 + rented_2) - moving cost (- parking cost in P3)

Problem 2 (original):  moving cost = 2 * |a|
Problem 3 (modified):  first bike 1 -> 2 is free (employee shuttle),
                       every other bike costs 2;
                       + INR 4 for each location holding more than 10 bikes
                         overnight (after moving).

Because the two locations evolve independently once (m1, m2) is fixed,
    P(n1', n2' | m1, m2) = P1(n1' | m1) * P2(n2' | m2)
so the expected next value is the small matrix product  P1 @ V @ P2.T.
"""
import numpy as np
from scipy.stats import poisson

MAX_BIKES = 20
MAX_MOVE = 5
GAMMA = 0.9
RENT = 10
MOVE_COST = 2
PARK_LIMIT, PARK_COST = 10, 4
THETA = 1e-4
N = MAX_BIKES + 1
ACTIONS = np.arange(-MAX_MOVE, MAX_MOVE + 1)


def location_model(lam_req, lam_ret):
    """For every morning count m: expected rental income R[m] and
    transition matrix P[m, n'] to the end-of-day count n'."""
    R = np.zeros(N)
    P = np.zeros((N, N))
    for m in range(N):
        for k in range(m + 1):                      # bikes actually rented
            p_k = poisson.pmf(k, lam_req) if k < m else poisson.sf(m - 1, lam_req)
            R[m] += p_k * RENT * k
            left = m - k
            for j in range(MAX_BIKES - left + 1):   # bikes returned
                p_j = (poisson.pmf(j, lam_ret) if j < MAX_BIKES - left
                       else poisson.sf(j - 1, lam_ret))
                P[m, left + j] += p_k * p_j
    return R, P


R1, P1 = location_model(3, 3)
R2, P2 = location_model(4, 2)


def action_cost(a, m1, m2, modified):
    if not modified:
        return MOVE_COST * abs(a)
    move = MOVE_COST * (a - 1 if a > 0 else -a)     # one bike 1->2 is free
    park = PARK_COST * ((m1 > PARK_LIMIT) + (m2 > PARK_LIMIT))
    return move + park


def q_value(V, n1, n2, a, modified):
    m1, m2 = min(n1 - a, MAX_BIKES), min(n2 + a, MAX_BIKES)
    return (R1[m1] + R2[m2] - action_cost(a, m1, m2, modified)
            + GAMMA * P1[m1] @ V @ P2[m2])


def feasible(n1, n2):
    return [a for a in ACTIONS if a <= n1 and -a <= n2]


def policy_iteration(modified):
    V = np.zeros((N, N))
    pi = np.zeros((N, N), dtype=int)
    log = []
    for it in range(1, 50):
        # ---- policy evaluation (iterative, in place) ----
        sweeps = 0
        while True:
            sweeps += 1
            delta = 0.0
            for n1 in range(N):
                for n2 in range(N):
                    v = q_value(V, n1, n2, pi[n1, n2], modified)
                    delta = max(delta, abs(v - V[n1, n2]))
                    V[n1, n2] = v
            if delta < THETA:
                break
        # ---- policy improvement (greedy) ----
        stable, changed = True, 0
        for n1 in range(N):
            for n2 in range(N):
                acts = feasible(n1, n2)
                qs = [q_value(V, n1, n2, a, modified) for a in acts]
                best = acts[int(np.argmax(qs))]
                if qs[acts.index(pi[n1, n2])] + 1e-9 < max(qs):
                    pi[n1, n2] = best
                    stable = False
                    changed += 1
        log.append((it, sweeps, changed, V[10, 10]))
        print(f"  iteration {it}: evaluation sweeps = {sweeps:>3}, "
              f"states changed = {changed:>3}, V(10,10) = {V[10, 10]:.2f}")
        if stable:
            return pi, V, log
    raise RuntimeError("policy iteration did not converge")


def print_policy(pi):
    print("  policy (rows: bikes at loc 1 = 20..0, cols: bikes at loc 2 = 0..20)")
    print("        " + "".join(f"{c:>3}" for c in range(N)))
    for n1 in range(MAX_BIKES, -1, -1):
        print(f"    {n1:>2} |" + "".join(f"{pi[n1, c]:>3}" for c in range(N)))


def main():
    import matplotlib
    matplotlib.use("Agg")
    import matplotlib.pyplot as plt
    print("Gbike bicycle rental - policy iteration")
    print(f"gamma={GAMMA}, max bikes={MAX_BIKES}, max move={MAX_MOVE}, "
          f"requests ~ Poisson(3,4), returns ~ Poisson(3,2), theta={THETA}")
    results = {}
    for modified, title in [(False, "Problem 2: original Gbike"),
                            (True, "Problem 3: free shuttle + parking cost")]:
        print(f"\n=== {title} ===")
        pi, V, _ = policy_iteration(modified)
        results[title] = (pi, V)
        print_policy(pi)
        print(f"  V(0,0) = {V[0, 0]:.2f}   V(10,10) = {V[10, 10]:.2f}   "
              f"V(20,20) = {V[20, 20]:.2f}")
        np.savetxt(f"results/{'p3' if modified else 'p2'}_policy.csv",
                   pi, fmt="%d", delimiter=",")
        np.savetxt(f"results/{'p3' if modified else 'p2'}_value.csv",
                   V, fmt="%.4f", delimiter=",")

    fig, axes = plt.subplots(2, 2, figsize=(10, 8.4))
    for col, (title, (pi, V)) in enumerate(results.items()):
        im = axes[0, col].imshow(pi, origin="lower", cmap="RdBu_r",
                                 vmin=-MAX_MOVE, vmax=MAX_MOVE)
        axes[0, col].set_title(f"{title}\npolicy (bikes moved 1->2)", fontsize=10)
        fig.colorbar(im, ax=axes[0, col], fraction=0.046)
        im = axes[1, col].imshow(V, origin="lower", cmap="viridis")
        axes[1, col].set_title("optimal value V*(n1, n2)", fontsize=10)
        fig.colorbar(im, ax=axes[1, col], fraction=0.046)
        for ax in axes[:, col]:
            ax.set_xlabel("bikes at location 2")
            ax.set_ylabel("bikes at location 1")
    fig.tight_layout()
    fig.savefig("results/gbike_policies.png", dpi=150)
    print("\nsaved plot: results/gbike_policies.png")


if __name__ == "__main__":
    main()
