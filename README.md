# 🚀 AuraSearch: High-Performance Hybrid Search Engine

## Project Overview

AuraSearch is an ultra-low latency, hybrid search engine built in **C++20**. It combines traditional keyword-based retrieval (**BM25**) with AI-driven semantic understanding (**Cosine Similarity**) to deliver precise results in microseconds. 

Built with high-frequency trading (HFT) principles in mind, the engine utilizes multithreading, pre-computed math, and hardware-level optimizations to search through 10,000+ documents with sub-millisecond backend latency.

---

## 🔥 Performance & Unique Features

This solution is engineered for absolute minimal latency and maximum throughput, leveraging modern C++ capabilities.

| Feature | Technical Implementation | Value |
| :--- | :--- | :--- |
| **Hybrid Search Core** | Dual-engine architecture utilizing BM25 for sparse retrieval and a Vector Matcher for dense retrieval. | **PRECISION:** Combines exact keyword matches with contextual AI understanding. |
| **Massive Throughput** | Optimized memory mapping to handle 10,000+ document ingestion and search without performance degradation. | **SCALABILITY:** Readily scales to large datasets without bottlenecking. |
| **Multithreaded Gateway** | Uses `std::async` to parallelize search tasks across available CPU cores. | **LOW LATENCY:** Cuts response times in half by effectively utilizing modern multi-core processors. |
| **Hardware Optimized** | Compiled with `-O3` and `-march=native` flags. | **SPEED:** Unlocks SIMD auto-vectorization and specialized CPU instructions for math-heavy cosine similarity. |
| **Sleek Web Interface** | Modern, dark-mode frontend communicating with the C++ backend via a RESTful API. | **USABILITY:** Provides a professional, clean, and interactive user experience. |

---

## 📊 System Metrics Summary (Typical)

The following metrics are achieved through hardware-level tuning and pre-computed mathematics:

| Task | Document Count | Latency (Avg) | **Status** |
| :--- | :--- | :--- | :--- |
| **Sparse Search (BM25)** | 10,000 Docs | **~~200-300 µs** | **SUCCESS** |
| **Dense Search (AI)** | 10,000 Docs | **~1200-1400 µs** | **SUCCESS** |
| **Total Hybrid Latency** | 10,000 Docs | **< 1700 µs** | **SUCCESS** |

---

## 📂 Project Structure
```text
AuraSearch/
├── src/                  # Core C++ source files
│   ├── main.cpp          # Entry point and API Gateway
│   ├── BM25.cpp          # Sparse retrieval logic
│   └── VectorMatcher.cpp # Dense semantic retrieval logic
├── include/              # Header files (.h / .hpp)
├── frontend/             # The Web Interface
│   ├── index.html        # Entry point for the browser
│   ├── style.css         # Dark-mode styling
│   └── app.js            # API communication logic
├── CMakeLists.txt        # Build configuration file
└── README.md             # Project documentation
```

---

## 🛠️ Setup and Execution

Before building, ensure you have the following installed on your system:
* **C++20 Compiler** (Clang 15.0+ or GCC 11.0+)
* **CMake** (3.15+)
* **Git**

### 1. Clone the Repository

Open your terminal and pull the code from the primary `CodeByRachit` repository:
```bash
git clone [https://github.com/CodeByRachit/AuraSearch.git](https://github.com/CodeByRachit/AuraSearch.git)
cd AuraSearch
```

### 2. Build the Project

Create a build directory and compile the C++ engine:

```bash
mkdir build && cd build
cmake ..
cmake --build .
```

### 3. Start the Backend Server

From the `build` directory, execute the compiled binary:

```bash
./AuraSearch
```
*The server will boot up, generate 10,000 synthetic documents, and begin listening for requests on `http://localhost:8080`.*

### 4. Launch the Frontend

Use the Live Server extension to open the frontend:
1. In VS Code, right-click `frontend/index.html`.
2. Select **Open with Live Server**.
3. Your browser will open the search interface at `http://127.0.0.1:5500`.

---

## 👨‍💻 Contributing

We use a Gitflow workflow. Please follow these steps to contribute:

1. **Switch to the development branch:**
   ```bash
   git checkout dev
   ```
2. **Create a feature branch:**
   ```bash
   git checkout -b feature/your-feature-name
   ```
3. **Commit your changes:**
   ```bash
   git commit -m "feat: added hardware-accelerated scoring"
   ```
4. **Push to dev:**
   ```bash
   git push origin feature/your-feature-name
   ```
5. **Open a Pull Request** targeting the `dev` branch.
