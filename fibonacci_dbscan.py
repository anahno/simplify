import numpy as np
from sklearn.cluster import DBSCAN
from sklearn.datasets import make_moons, make_circles, make_blobs
from sklearn.metrics import silhouette_score
from sklearn.preprocessing import StandardScaler
import matplotlib.pyplot as plt

def generate_fibonacci_sequence(n_terms):
    """Generates a Fibonacci sequence of a given number of terms."""
    if n_terms <= 0:
        return []
    elif n_terms == 1:
        return [0]

    sequence = [0, 1]
    while len(sequence) < n_terms:
        next_fib = sequence[-1] + sequence[-2]
        sequence.append(next_fib)
    return sequence

def generate_fibonacci_eps(min_eps, max_eps, n_candidates):
    """
    Generates a sequence of eps candidates based on Fibonacci numbers scaled
    into a given range.
    """
    fib_seq = generate_fibonacci_sequence(n_candidates)
    if not fib_seq:
        return []

    max_fib = fib_seq[-1] if fib_seq else 1

    # Scale Fibonacci numbers to the range [min_eps, max_eps]
    scaled_eps = [min_eps + (f / max_fib) * (max_eps - min_eps) for f in fib_seq]

    return sorted(list(set(scaled_eps))) # Return sorted unique values

# --- Main Execution ---
if __name__ == "__main__":
    # --- Generate Synthetic Datasets ---
    n_samples = 1500
    random_state = 170

    datasets = {
        "moons": make_moons(n_samples=n_samples, noise=0.05, random_state=random_state),
        "circles": make_circles(n_samples=n_samples, factor=0.5, noise=0.05, random_state=random_state),
        "blobs": make_blobs(n_samples=n_samples, centers=3, cluster_std=0.6, random_state=random_state)
    }

    # --- Parameters for Fibonacci Search ---
    min_eps = 0.1
    max_eps = 5.0
    n_candidates = 15  # Number of Fibonacci-based eps values to test
    min_samples = 5

    # --- Loop through each dataset for analysis ---
    for name, (X, y) in datasets.items():
        # Standardize datasets
        X = StandardScaler().fit_transform(X)

        # Generate eps candidates using Fibonacci scaling
        eps_candidates = generate_fibonacci_eps(min_eps, max_eps, n_candidates)

        best_score = -1
        best_eps = -1
        best_labels = None

        # --- Find the best eps using Silhouette Score ---
        for eps in eps_candidates:
            if eps == 0: continue # eps must be > 0

            db = DBSCAN(eps=eps, min_samples=min_samples)
            labels = db.fit_predict(X)

            # Check for valid clustering result for silhouette score
            if len(set(labels)) > 1:
                score = silhouette_score(X, labels)
                if score > best_score:
                    best_score = score
                    best_eps = eps
                    best_labels = labels

        # --- Print the best results for the current dataset ---
        print(f"Dataset: {name}")
        if best_labels is not None:
            print(f"  Best eps: {best_eps:.4f}")
            print(f"  Silhouette Score: {best_score:.4f}")

            # --- Plot the results ---
            plt.figure(figsize=(8, 6))
            plt.scatter(X[:, 0], X[:, 1], c=best_labels, cmap='viridis', s=50)
            plt.title(f'DBSCAN with Fibonacci Eps Search on {name} Dataset\nBest Eps: {best_eps:.4f}, Score: {best_score:.4f}')
            plt.xlabel('Feature 1')
            plt.ylabel('Feature 2')
            plt.grid(True)
            plt.show()
        else:
            print("  Could not find a valid clustering solution.")
