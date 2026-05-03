# 🚀 AuraSearch: High-Performance Hybrid Search Engine

## Project Overview

AuraSearch is an ultra-low latency, hybrid search engine built in **C++20**. It combines traditional keyword-based retrieval (**BM25**) with AI-driven semantic understanding (**Cosine Similarity**) to deliver precise results across massive datasets in milliseconds.

Built with high-frequency trading (HFT) principles in mind, the engine utilizes strict contiguous memory layouts, L1 cache prefetching, and hardware-level SIMD vectorization to search through 1,000,000 high-dimensional documents with a maximum backend latency of **~21,000 µs (21 ms)**.

---

## 🔥 Performance & Unique Features

This solution is engineered for absolute minimal latency and maximum throughput by aggressively minimizing heap allocations and optimizing the memory wall.

| Feature | Technical Implementation | Value |
| :--- | :--- | :--- |
| **Hybrid Search Core** | Dual-engine architecture utilizing BM25 for sparse retrieval and a Vector Matcher for dense retrieval. | **PRECISION:** Combines exact keyword matches with contextual AI understanding. |
| **Zero-Allocation Hot Path** | Pre-allocated vectors and strict sequential processing without OS thread-spawning overhead. | **LOW LATENCY:** Bypasses operating system context switching and locks during search execution. |
| **L1 Cache Optimization** | Dense contiguous data structures (using `float` instead of `double`) to halve memory footprint to ~384MB. | **THROUGHPUT:** Prevents RAM bandwidth bottlenecks and perfectly feeds the CPU cache. |
| **Hardware Accelerated** | Compiled with `-O3`, `-ffast-math`, and `-march=native` flags. | **SPEED:** Unlocks compiler-hinted SIMD auto-vectorization (`#pragma clang loop vectorize`) for massive dot-product math. |
| **Sleek Web Interface** | Modern, dark-mode frontend communicating with the C++ backend via a RESTful API. | **USABILITY:** Provides a professional, clean, and interactive user experience. |

---

## 📊 System Metrics Summary (Exact Math)

The following metrics are achieved on local Apple Silicon hardware using brute-force Exact KNN (no approximate graphs) over **1 million records**:

| Task | Document Count | Latency (Avg) | **Status** |
| :--- | :--- | :--- | :--- |
| **Sparse Search (BM25)** | 1,000,000 Docs | **~1,500 µs** | **SUCCESS** |
| **Dense Search (AI)** | 1,000,000 Docs | **~19,500 µs** | **SUCCESS** |
| **Total Hybrid Latency** | 1,000,000 Docs | **Max 21,000 µs** | **SUCCESS** |

---

## 📂 Project Structure
```text
AuraSearch/
├── src/                  # Core C++ source files
│   ├── main.cpp          # Entry point and API Gateway
│   ├── BM25Scorer.cpp    # Sparse retrieval logic
│   └── VectorMatcher.cpp # Dense semantic retrieval logic
├── include/              # Header files (.h / .hpp)
├── frontend/             # The Web Interface
│   ├── index.html        # Entry point for the browser
│   ├── style.css         # Dark-mode styling
│   └── app.js            # API communication logic
├── CMakeLists.txt        # Build configuration file
├── .gitignore            # Git exclusion rules
└── README.md             # Project documentation
```

---

## 🛠️ Setup and Execution

Before building, ensure you have the following installed on your system:
* **C++20 Compiler** (Clang 15.0+ or GCC 11.0+)
* **CMake** (3.15+)
* **Git**

### 1. Clone the Repository
Open your terminal and pull the code from the primary repository:
```bash
git clone [https://github.com/CodeByRachit/AuraSearch.git](https://github.com/CodeByRachit/AuraSearch.git)
cd AuraSearch
```

### 2. Build the Project (Release Mode)
To achieve the 21ms latency, you must compile in **Release mode** to unlock hardware optimizations. Create a build directory and compile:
```bash
mkdir build && cd build
cmake -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_FLAGS="-O3 -march=native -ffast-math" ..
cmake --build .
```

### 3. Start the Backend Server
From the `build` directory, execute the compiled binary:
```bash
./AuraSearch
```
*The server will boot up, generate 1,000,000 synthetic documents, load them into the Inverted Index, and begin listening for requests on `http://localhost:8080`.*

### 4. Launch the Frontend
Use the Live Server extension to open the frontend:
1. In VS Code, right-click `frontend/index.html`.
2. Select **Open with Live Server**.
3. Your browser will open the search interface at `http://127.0.0.1:5500`.

---

## 👨‍💻 Contributing

We use a standard branching workflow. Please follow these steps to contribute:

1. **Pull the latest changes:**
   ```bash
   git pull origin main
   ```
2. **Create a feature branch:**
   ```bash
   git checkout -b feature/your-feature-name
   ```
3. **Commit your changes:**
   ```bash
   git add .
   git commit -m "feat: added hardware-accelerated scoring"
   ```
4. **Push to the repository:**
   ```bash
   git push -u origin feature/your-feature-name
   ```
5. **Open a Pull Request** targeting the `dev` branch.
