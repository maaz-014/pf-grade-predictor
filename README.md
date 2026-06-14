# 📊 Student Grade Predictor using Linear Regression

A command-line application written in **C** that predicts a student's final exam score, GPA, and letter grade using a **Linear Regression** model trained on historical student data.

---

## 🚀 Features

- 📥 **Takes student inputs** — Mid 1, Mid 2, Quiz, and Assignment weightages
- 🧠 **Trains a Linear Regression model** from scratch on historical data (80/20 train-test split)
- 📈 **Predicts final exam weightage** using the learned regression line
- 🎓 **Maps prediction to GPA** (4.0 scale) and **Letter Grade** (A+ to F)
- 📉 **Computes RMSE** (Root Mean Squared Error) to evaluate model accuracy
- 🎨 **Color-coded terminal output** for a clean, readable CLI experience

---

## 🛠️ How It Works

1. The program reads historical student score data from `student_scores.txt`
2. **80%** of the data is used to train the linear regression model
3. The model computes the **slope (m)** and **intercept (c)** using:
   - Pearson Correlation Coefficient
   - Standard Deviation of features
4. The learned equation `y = mx + c` predicts the final exam score
5. The remaining **20%** is used to calculate **RMSE** for validation

---

## 📂 Project Structure

```
pf-grade-predictor/
├── linear_regression.c    # Main source code
├── student_scores.txt     # Training dataset (overall → final scores)
└── README.md
```

---

## ▶️ How to Run

### Prerequisites
- GCC compiler (MinGW on Windows or GCC on Linux/Mac)

### Compile
```bash
gcc linear_regression.c -o grade_predictor -lm
```

### Run
```bash
./grade_predictor
```
> On Windows: `grade_predictor.exe`

---

## 📋 Sample Run

```
-----------Welcome to pf grade predictor-------------

Enter weightage for Mid1 (out of 15) : 12
Enter weightage for Mid2 (out of 15) : 11
Enter weightage for quizes (out of 10) : 8
Enter weightage for assignments (out of 10) : 9

------------ Menu --------------
1. Show linear regression coefficients (m and c)
2. Show predicted final weightage
3. Show predicted GPA and Grade
4. Show Root Mean Squared Error (RMSE)
5. Exit
```

---

## 📊 Dataset Format (`student_scores.txt`)

Each line contains two space-separated values:
```
<overall_weightage_out_of_50>  <final_weightage_out_of_50>
```

Example:
```
38.5 42.0
29.0 31.5
45.0 47.5
...
```

---

## 🧮 Algorithms Used

| Concept | Description |
|---|---|
| **Linear Regression** | Finds best-fit line: `y = mx + c` |
| **Pearson Correlation (r)** | Measures strength of relationship between variables |
| **Standard Deviation** | Measures data spread to compute slope |
| **RMSE** | Evaluates prediction error on test data |
| **80/20 Split** | 80% training, 20% testing |

---

## 🏫 Grade Boundaries

| Marks | Grade | GPA |
|---|---|---|
| 90 – 100 | A+ | 4.00 |
| 86 – 89 | A | 4.00 |
| 82 – 85 | A- | 3.67 |
| 78 – 81 | B+ | 3.33 |
| 74 – 77 | B | 3.00 |
| 70 – 73 | B- | 2.77 |
| 66 – 69 | C+ | 2.33 |
| 62 – 65 | C | 2.00 |
| 58 – 61 | C- | 1.77 |
| 54 – 57 | D+ | 1.33 |
| 50 – 53 | D | 1.00 |
| 0 – 49 | F | 0.00 |

---

## 👤 Author

**Maaz Asif**  
BS Computer Science  

---

## 📄 License

This project is open source and available under the [MIT License](LICENSE).
