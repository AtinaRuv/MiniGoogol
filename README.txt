# Mini Search Engine

A lightweight, C++ text search engine that implements TF-IDF (Term Frequency-Inverse Document Frequency) scoring with cosine similarity for document ranking. This project demonstrates fundamental information retrieval concepts in a simple, efficient implementation.

## Features

- **TF-IDF Scoring**: Computes term frequency and inverse document frequency for accurate relevance ranking
- **Cosine Similarity**: Uses vector space model to calculate document similarity to queries
- **Stop Word Filtering**: Removes common words (the, a, an, etc.) to improve search quality
- **Interactive Queries**: Real-time search interface with ranked results
- **Cross-Platform**: Works on Windows with MinGW/GCC and other C++17 compatible compilers

## Technical Overview

The search engine processes a collection of text documents and builds:
- **Term Frequency (TF)** maps for each document
- **Inverse Document Frequency (IDF)** scores for each term
- **TF-IDF vectors** for all documents
- **Precomputed document norms** for efficient cosine similarity calculation

When you enter a query, the engine:
1. Tokenizes and filters stop words from the query
2. Computes TF-IDF scores for query terms
3. Calculates cosine similarity between query and all documents
4. Returns ranked results with similarity scores

## Installation

### Prerequisites
- C++17 compatible compiler (GCC 8+, Clang 7+, MSVC 2017+)
- Windows: MinGW-w64 or Visual Studio
- Linux/macOS: GCC or Clang

### Build Instructions

#### Option 1: Using VS Code (Recommended)
1. Open the project folder in VS Code
2. Press `Ctrl+Shift+P` and run "Tasks: Run Build Task"
3. Select "build (g++ -std=c++17)"
4. The executable `search.exe` will be created

#### Option 2: Command Line
```bash
# Windows (PowerShell/CMD)
g++ -std=c++17 main.cpp -O2 -o search.exe

# Linux/macOS
g++ -std=c++17 main.cpp -O2 -o search

# If you get filesystem linking errors on older GCC:
g++ -std=c++17 main.cpp -O2 -o search.exe -lstdc++fs
```

## Usage

### Running the Search Engine
```bash
# Windows
.\search.exe

# Linux/macOS
./search
```

### Sample Session
```
Enter query, or type 'exit123' to quit: artificial intelligence
Results for query: artificial intelligence

Document: docs1.txt, Similarity: 0.8944
Document: docs3.txt, Similarity: 0.4472

Enter query, or type 'exit123' to quit: machine learning
Results for query: machine learning

Document: docs2.txt, Similarity: 0.7071
Document: docs4.txt, Similarity: 0.3536

Enter query, or type 'exit123' to quit: exit123
```

## Document Collection

Place your text documents in the `docs/` directory with `.txt` extension. The search engine will automatically:
- Discover all `.txt` files in the `docs/` folder
- Read and index their contents
- Build the search index on startup

### Sample Documents Included
- `docs1.txt` - Artificial intelligence overview
- `docs2.txt` - Machine learning concepts  
- `docs3.txt` - Technology trends
- `docs4.txt` - Data science topics
- `docs5.txt` - Programming concepts

## Project Structure
```
minisearchengine/
├── main.cpp              # Main search engine implementation
├── search.exe            # Compiled executable (after build)
├── README.txt            # This file
├── docs/                 # Document collection
│   ├── docs1.txt
│   ├── docs2.txt
│   ├── docs3.txt
│   ├── docs4.txt
│   └── docs5.txt
└── .vscode/              # VS Code configuration
    └── tasks.json        # Build tasks
```

## Implementation Details

### Core Components
- **Tokenization**: Converts text to lowercase, removes punctuation, filters stop words
- **TF Calculation**: Counts term occurrences per document
- **IDF Calculation**: Measures term importance across the collection using log(N/df)
- **Vector Normalization**: Precomputes document norms for efficient similarity calculation
- **Query Processing**: Real-time TF-IDF computation for user queries

### Data Structures
- `unordered_map<string, vector<int>> TF` - Term frequencies per document
- `map<string, set<int>> whereContained` - Document sets containing each term
- `unordered_map<string, double> IDF` - Inverse document frequency scores
- `unordered_map<string, vector<double>> TFIDF` - TF-IDF vectors for all documents

### Performance Features
- **Memory Efficient**: Uses sparse representations for term vectors
- **Fast Queries**: Precomputed norms enable O(|query|) similarity calculation
- **Optimized I/O**: Efficient file reading and parsing

## Compatibility Notes

### MinGW/GCC Compatibility
This version uses Win32 API for file enumeration instead of `std::filesystem` to ensure compatibility with older MinGW distributions. If you have a modern compiler (GCC 9+), you can use the filesystem version.

### Upgrading to std::filesystem
If you want to use `std::filesystem` instead of Win32 API:
1. Install MSYS2 and modern mingw-w64: `pacman -S mingw-w64-x86_64-gcc`
2. Update VS Code tasks to point to the new compiler
3. The code already includes `namespace fs = std::filesystem;` for easy switching

## Contributing

1. Fork the repository
2. Create a feature branch: `git checkout -b feature-name`
3. Make your changes and test thoroughly
4. Commit your changes: `git commit -am 'Add feature'`
5. Push to the branch: `git push origin feature-name`
6. Submit a pull request

## Authors

- Atina Ruvinova - Initial work and implementation

## Acknowledgments

- TF-IDF algorithm based on classical information retrieval techniques
- Cosine similarity implementation for document ranking
- Stop word list compiled from common English language patterns
