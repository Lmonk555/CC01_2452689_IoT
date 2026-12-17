"""T09: unsupervised anomaly detection on the gateway (Isolation Forest)."""
from collections import deque

import numpy as np
from sklearn.ensemble import IsolationForest


class AnomalyDetector:
    def __init__(self, warmup=30, refit_every=60, window=300, threshold=-0.11):
        self.rows = deque(maxlen=window)   # normal samples only (see _features)
        self.recent = deque(maxlen=20)     # last raw (temp, hum) pairs
        self.warmup, self.refit_every, self.threshold = warmup, refit_every, threshold
        self.model, self.seen, self.prev = None, 0, None

    def _features(self, temp, hum):
        """Distance from the recent average and the last step, for both quantities.
        These stay stable when the room slowly warms up, unlike the raw values."""
        if self.recent:
            mean_t = sum(r[0] for r in self.recent) / len(self.recent)
            mean_h = sum(r[1] for r in self.recent) / len(self.recent)
            step_t, step_h = temp - self.prev[0], hum - self.prev[1]
        else:
            mean_t, mean_h, step_t, step_h = temp, hum, 0.0, 0.0
        return [temp - mean_t, hum - mean_h, step_t, step_h]

    def update(self, temp, hum):
        """Returns (is_anomaly, score). Score is None until the model is trained."""
        row = self._features(temp, hum)
        self.prev = (temp, hum)
        self.recent.append((temp, hum))
        self.seen += 1

        score, flagged = None, False
        if self.model is not None:
            score = float(self.model.decision_function([row])[0])
            flagged = score < self.threshold
        if not flagged:                    # keep anomalies out of the training data
            self.rows.append(row)

        due = self.model is None and self.seen >= self.warmup
        due = due or (self.model is not None and self.seen % self.refit_every == 0)
        if due and len(self.rows) >= 20:
            self.model = IsolationForest(n_estimators=100, random_state=0).fit(np.array(self.rows))
        return flagged, score
