import pandas as pd
import joblib

from pathlib import Path
from sklearn.model_selection import train_test_split
from sklearn.ensemble import RandomForestClassifier
from sklearn.metrics import (
    accuracy_score,
    classification_report,
    confusion_matrix,
)

ROOT = Path(__file__).resolve().parents[1]
DATASET_PATH = ROOT / "pairwise_dataset.csv"
MODEL_PATH = Path(__file__).resolve().parent / "pairwise_scheduler.pkl"


def main() -> None:
    if not DATASET_PATH.exists():
        raise FileNotFoundError(
            f"Dataset not found at {DATASET_PATH}. "
            "Run the C++ decision-data generation workflow first."
        )

    df = pd.read_csv(DATASET_PATH)
    if "A_is_better" not in df.columns:
        raise ValueError("Dataset must contain the target column 'A_is_better'.")

    print("Dataset shape:", df.shape)
    print(df.head())

    X = df.drop(columns=["A_is_better"])
    y = df["A_is_better"]

    X_train, X_test, y_train, y_test = train_test_split(
        X,
        y,
        test_size=0.20,
        random_state=42,
        stratify=y,
    )

    model = RandomForestClassifier(
        n_estimators=300,
        random_state=42,
        n_jobs=-1,
    )
    model.fit(X_train, y_train)

    prediction = model.predict(X_test)
    print("\nAccuracy")
    print("----------------")
    print(accuracy_score(y_test, prediction))

    print("\nClassification report")
    print("----------------")
    print(classification_report(y_test, prediction))

    print("\nConfusion matrix")
    print("----------------")
    print(confusion_matrix(y_test, prediction))

    importance = pd.DataFrame(
        {"Feature": X.columns, "Importance": model.feature_importances_}
    ).sort_values("Importance", ascending=False)
    print("\nFeature importance")
    print("----------------")
    print(importance.to_string(index=False))

    joblib.dump(model, MODEL_PATH)
    print(f"\nSaved model to {MODEL_PATH}")


if __name__ == "__main__":
    main()
