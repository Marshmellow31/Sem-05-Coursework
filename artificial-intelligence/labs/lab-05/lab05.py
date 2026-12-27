"""Lab 5: fit a diagonal-covariance GMM with EM and compare with K-means."""

from itertools import permutations
from pathlib import Path

import matplotlib

matplotlib.use("Agg")

import matplotlib.pyplot as plt
import numpy as np
from matplotlib.patches import Ellipse
from sklearn.cluster import KMeans


SEED = 3675
POINTS_PER_CLUSTER = 150
NUMBER_OF_CLUSTERS = 3
MAX_ITERATIONS = 100
TOLERANCE = 1e-4
MIN_VARIANCE = 1e-4
OUTPUT_DIR = Path(__file__).parent / "screenshots"


def make_data():
    """Create three 2D Gaussian groups and keep their true group numbers."""
    rng = np.random.default_rng(SEED)
    means = np.array([[-2.5, 0.0], [0.0, 2.4], [2.5, 0.0]])
    standard_deviations = np.array([[1.5, 0.55], [0.65, 1.45], [1.25, 0.7]])

    groups = []
    labels = []
    for group in range(NUMBER_OF_CLUSTERS):
        points = rng.normal(
            loc=means[group],
            scale=standard_deviations[group],
            size=(POINTS_PER_CLUSTER, 2),
        )
        groups.append(points)
        labels.extend([group] * POINTS_PER_CLUSTER)

    return np.vstack(groups), np.array(labels), means, standard_deviations


def diagonal_gaussian_density(points, mean, variance):
    """Return each point's probability density for one diagonal Gaussian."""
    difference = points - mean
    denominator = 2 * np.pi * np.sqrt(variance[0] * variance[1])
    exponent = -0.5 * np.sum((difference**2) / variance, axis=1)
    return np.exp(exponent) / denominator


def expectation_step(points, weights, means, variances):
    """Calculate component responsibilities and the data log-likelihood."""
    probabilities = np.zeros((len(points), NUMBER_OF_CLUSTERS))
    for component in range(NUMBER_OF_CLUSTERS):
        probabilities[:, component] = weights[component] * diagonal_gaussian_density(
            points, means[component], variances[component]
        )

    total_probability = probabilities.sum(axis=1, keepdims=True)
    responsibilities = probabilities / np.maximum(total_probability, 1e-12)
    log_likelihood = np.log(np.maximum(total_probability, 1e-12)).sum()
    return responsibilities, log_likelihood


def maximization_step(points, responsibilities):
    """Update mixture weights, means, and diagonal variances."""
    counts = responsibilities.sum(axis=0)
    safe_counts = np.maximum(counts, 1e-12)
    weights = counts / len(points)
    means = (responsibilities.T @ points) / safe_counts[:, None]

    variances = np.zeros((NUMBER_OF_CLUSTERS, 2))
    for component in range(NUMBER_OF_CLUSTERS):
        difference = points - means[component]
        weighted_square = responsibilities[:, component, None] * (difference**2)
        variances[component] = weighted_square.sum(axis=0) / safe_counts[component]

    variances = np.maximum(variances, MIN_VARIANCE)
    return weights, means, variances


def fit_gmm(points):
    """Fit a three-component diagonal GMM using the EM algorithm."""
    # K-means gives a simple, unlabeled starting point for the three Gaussians.
    initial_kmeans = KMeans(
        n_clusters=NUMBER_OF_CLUSTERS, n_init=10, random_state=SEED
    ).fit(points)
    initial_labels = initial_kmeans.labels_

    weights = np.zeros(NUMBER_OF_CLUSTERS)
    means = np.zeros((NUMBER_OF_CLUSTERS, 2))
    variances = np.zeros((NUMBER_OF_CLUSTERS, 2))
    for component in range(NUMBER_OF_CLUSTERS):
        component_points = points[initial_labels == component]
        weights[component] = len(component_points) / len(points)
        means[component] = component_points.mean(axis=0)
        variances[component] = np.maximum(
            component_points.var(axis=0), MIN_VARIANCE
        )

    likelihood_history = []
    responsibilities = None
    for iteration in range(MAX_ITERATIONS):
        responsibilities, log_likelihood = expectation_step(
            points, weights, means, variances
        )
        likelihood_history.append(log_likelihood)

        # Stop when the log-likelihood barely changes between steps.
        if iteration > 0 and abs(log_likelihood - likelihood_history[-2]) < TOLERANCE:
            break
        if iteration == MAX_ITERATIONS - 1:
            break

        weights, means, variances = maximization_step(points, responsibilities)

    final_labels = responsibilities.argmax(axis=1)
    return weights, means, variances, final_labels, likelihood_history


def align_labels(predicted_labels, reference_labels):
    """Rename cluster IDs to best match the known generating labels."""
    best_labels = predicted_labels.copy()
    best_matches = -1
    best_order = None

    # There are only 3! = 6 possible ways to rename three cluster IDs.
    for order in permutations(range(NUMBER_OF_CLUSTERS)):
        renamed = np.array([order[label] for label in predicted_labels])
        matches = np.sum(renamed == reference_labels)
        if matches > best_matches:
            best_matches = matches
            best_labels = renamed
            best_order = order

    accuracy = best_matches / len(reference_labels)
    return best_labels, accuracy, best_order


def plot_data(points, true_labels):
    """Save the true-label and unlabeled views of the generated points."""
    fig, axes = plt.subplots(1, 2, figsize=(10, 4.2))
    axes[0].scatter(points[:, 0], points[:, 1], c=true_labels, cmap="tab10", s=16)
    axes[0].set_title("Generated points with true groups")
    axes[0].set_xlabel("x")
    axes[0].set_ylabel("y")
    axes[1].scatter(points[:, 0], points[:, 1], color="#4776a8", s=16)
    axes[1].set_title("Same points without labels")
    axes[1].set_xlabel("x")
    axes[1].set_ylabel("y")
    for axis in axes:
        axis.grid(alpha=0.2)
    fig.tight_layout()
    fig.savefig(OUTPUT_DIR / "data_generation.png", dpi=180)
    plt.close(fig)


def plot_gmm(points, labels, means, variances):
    """Save GMM assignments with fitted two-standard-deviation ellipses."""
    fig, axis = plt.subplots(figsize=(6.2, 5.2))
    axis.scatter(points[:, 0], points[:, 1], c=labels, cmap="tab10", s=18)

    for component in range(NUMBER_OF_CLUSTERS):
        ellipse = Ellipse(
            xy=means[component],
            width=4 * np.sqrt(variances[component, 0]),
            height=4 * np.sqrt(variances[component, 1]),
            edgecolor="black",
            facecolor="none",
            linestyle="--",
            linewidth=1.8,
        )
        axis.add_patch(ellipse)
        axis.scatter(means[component, 0], means[component, 1], marker="x", s=80, c="black")

    axis.set_title("GMM-EM assignments and fitted 2-sigma ellipses")
    axis.set_xlabel("x")
    axis.set_ylabel("y")
    axis.grid(alpha=0.2)
    fig.tight_layout()
    fig.savefig(OUTPUT_DIR / "gmm_fit.png", dpi=180)
    plt.close(fig)


def plot_likelihood(likelihood_history):
    """Save the log-likelihood as EM runs."""
    fig, axis = plt.subplots(figsize=(6.2, 4.2))
    iterations = np.arange(1, len(likelihood_history) + 1)
    axis.plot(iterations, likelihood_history, marker="o", color="#2b7a4b")
    axis.set_title("GMM log-likelihood during EM")
    axis.set_xlabel("Iteration")
    axis.set_ylabel("Log-likelihood")
    axis.grid(alpha=0.3)
    fig.tight_layout()
    fig.savefig(OUTPUT_DIR / "log_likelihood.png", dpi=180)
    plt.close(fig)


def plot_comparison(points, gmm_labels, kmeans_labels, disagreements):
    """Save aligned GMM and K-means results; circle disagreements."""
    fig, axes = plt.subplots(1, 2, figsize=(10, 4.2))
    axes[0].scatter(points[:, 0], points[:, 1], c=gmm_labels, cmap="tab10", s=18)
    axes[0].set_title("GMM-EM assignments")
    axes[1].scatter(points[:, 0], points[:, 1], c=kmeans_labels, cmap="tab10", s=18)
    axes[1].set_title("K-means assignments")

    for axis in axes:
        axis.scatter(
            points[disagreements, 0],
            points[disagreements, 1],
            facecolors="none",
            edgecolors="black",
            s=75,
            linewidths=1.2,
            label="Different assignment",
        )
        axis.set_xlabel("x")
        axis.set_ylabel("y")
        axis.grid(alpha=0.2)
        axis.legend(loc="best", fontsize=8)

    fig.tight_layout()
    fig.savefig(OUTPUT_DIR / "kmeans_comparison.png", dpi=180)
    plt.close(fig)


def main():
    OUTPUT_DIR.mkdir(exist_ok=True)
    points, true_labels, true_means, true_stds = make_data()
    plot_data(points, true_labels)

    weights, means, variances, gmm_labels, likelihood_history = fit_gmm(points)
    kmeans_labels = KMeans(
        n_clusters=NUMBER_OF_CLUSTERS, n_init=10, random_state=SEED
    ).fit_predict(points)

    gmm_aligned, gmm_accuracy, gmm_order = align_labels(gmm_labels, true_labels)
    kmeans_aligned, kmeans_accuracy, kmeans_order = align_labels(
        kmeans_labels, true_labels
    )
    disagreements = np.flatnonzero(gmm_aligned != kmeans_aligned)

    # Reorder the Gaussian parameters so ellipse colors match the aligned labels.
    aligned_means = np.zeros_like(means)
    aligned_variances = np.zeros_like(variances)
    for old_label, true_label in enumerate(gmm_order):
        aligned_means[true_label] = means[old_label]
        aligned_variances[true_label] = variances[old_label]

    plot_gmm(points, gmm_aligned, aligned_means, aligned_variances)
    plot_likelihood(likelihood_history)
    plot_comparison(points, gmm_aligned, kmeans_aligned, disagreements)

    print("LAB 5: GMM-EM AND K-MEANS")
    print(f"Points: {len(points)} ({POINTS_PER_CLUSTER} in each of 3 groups)")
    print(f"Random seed: {SEED}")
    print(f"True means:\n{true_means}")
    print(f"True standard deviations:\n{true_stds}")
    print(f"GMM iterations: {len(likelihood_history)}")
    print(f"Starting log-likelihood: {likelihood_history[0]:.3f}")
    print(f"Final log-likelihood: {likelihood_history[-1]:.3f}")
    print(f"Final GMM weights: {np.round(weights, 3)}")
    print(f"GMM accuracy after label matching: {gmm_accuracy:.1%}")
    print(f"K-means accuracy after label matching: {kmeans_accuracy:.1%}")
    print(f"GMM label order: {gmm_order}")
    print(f"K-means label order: {kmeans_order}")
    print(f"Points assigned differently after label matching: {len(disagreements)}")
    group_counts = np.bincount(true_labels[disagreements], minlength=NUMBER_OF_CLUSTERS)
    print(f"Disagreements by true group: {group_counts}")
    print(f"Plots saved to: {OUTPUT_DIR}")


if __name__ == "__main__":
    main()
