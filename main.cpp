#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <unordered_map>
#include <unordered_set>
#include <cmath>
#include <algorithm>
#include <cctype>
#include <iomanip>
#include <filesystem>

namespace fs = std::filesystem;
using namespace std;

vector<string> fileNames;
vector<string> fileContents;
unordered_map<string, vector<int>> TF;
map<string, set<int>> whereContained;
unordered_map<string, double> IDF;
unordered_map<string, vector<double>> TFIDF;
int n = 0;

const unordered_set<string> STOP = {
    "the", "a", "an", "and", "or", "but", "is", "are", "was", "were", "be", "been", "am",
    "to", "of", "in", "on", "for", "with", "as", "by", "at", "from", "that", "this", "it",
    "into", "than", "then", "so", "such", "if", "not", "no", "do", "does", "did", "done",
    "can", "could", "should", "would", "will", "shall", "may", "might", "you", "your",
    "i", "we", "they", "them", "he", "she", "his", "her", "their", "our", "us"};

vector<string> tokenize(const string &text, int docId) {
    vector<string> tokens;
    string clean;
    clean.reserve(text.size());
    for (unsigned char uc : text)
        clean += isalpha(uc) ? (char)tolower(uc) : ' ';

    istringstream ss(clean);
    string token;
    while (ss >> token) {
        if (STOP.count(token)) continue;
        tokens.push_back(token);

        if (TF[token].size() < (size_t)n) TF[token].resize(n, 0);
        TF[token][docId]++;
        whereContained[token].insert(docId);
    }
    return tokens;
}

bool sortByImportance(const pair<int, double> &a, const pair<int, double> &b) {
    return a.second > b.second;
}

string makeSnippet(const string& text, const string& term, int window = 40) {
    size_t pos = text.find(term);
    if (pos == string::npos) return "";
    int start = max(0, (int)pos - window);
    int end = min((int)text.size(), (int)pos + (int)term.size() + window);
    string snippet = text.substr(start, end - start);
    for (char& c : snippet) if (c == '\n' || c == '\r') c = ' ';
    return "..." + snippet + "...";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << fixed << setprecision(3);

    for (auto &entry : fs::directory_iterator("docs"))
        if (entry.is_regular_file() && entry.path().extension() == ".txt")
            fileNames.push_back(entry.path().filename().string());

    sort(fileNames.begin(), fileNames.end());
    n = fileNames.size();
    if (n == 0) { cout << "No .txt files found in docs/" << endl; return 0; }

    cout << "Indexed " << n << " documents." << endl;

    for (int id = 0; id < n; id++) {
        ifstream file("docs/" + fileNames[id]);
        stringstream buffer; buffer << file.rdbuf();
        fileContents.push_back(buffer.str());
        tokenize(fileContents.back(), id);
    }

    for (auto &p : whereContained) {
        int df = p.second.size();
        IDF[p.first] = log10((double)n / df);
    }

    for (auto &p : TF) {
        TFIDF[p.first].resize(n, 0.0);
        for (int i = 0; i < n; i++)
            TFIDF[p.first][i] = (double)TF[p.first][i] * IDF[p.first];
    }

    vector<double> docNorm(n, 0.0);
    for (int i = 0; i < n; i++) {
        double acc = 0.0;
        for (auto &kv : TFIDF) acc += kv.second[i] * kv.second[i];
        docNorm[i] = sqrt(acc);
    }

    string query;
    while (true) {
        cout << "Enter query, or type 'exit123' to quit: " << flush;
        if (!getline(cin, query) || query == "exit123") break;

        for (char &c : query) c = (char)tolower((unsigned char)c);

        unordered_map<string, double> queryTF;
        istringstream ss(query); string token;
        while (ss >> token) if (!STOP.count(token)) queryTF[token]++;

        unordered_map<string, double> queryTFIDF;
        for (auto &q : queryTF) if (IDF.count(q.first))
            queryTFIDF[q.first] = q.second * IDF[q.first];

        if (queryTFIDF.empty()) { cout << "No matching terms." << endl << endl; continue; }

        double queryNorm = 0.0;
        for (auto &q : queryTFIDF) queryNorm += q.second * q.second;
        queryNorm = sqrt(queryNorm);
        if (queryNorm == 0.0) { cout << "Query has zero norm." << endl << endl; continue; }

        unordered_map<int, double> dot;
        for (auto &q : queryTFIDF) {
            auto it = TFIDF.find(q.first);
            if (it == TFIDF.end()) continue;
            for (int docId : whereContained[q.first])
                dot[docId] += q.second * it->second[docId];
        }

        vector<pair<int, double>> scores;
        for (auto &kv : dot) {
            double denom = docNorm[kv.first] * queryNorm;
            double score;
            if(denom > 0.0) score=kv.second / denom;
            else score=0.0;
            if (score > 0.0) scores.push_back({kv.first, score});
        }

        sort(scores.begin(), scores.end(), sortByImportance);
        if (scores.empty()) { cout << "(no documents matched)" << endl; continue; }

        cout << "Results:" << endl;
        int K = 5;
        for (int i = 0; i < (int)scores.size() && i < K; i++) {
            int docId = scores[i].first;
            vector<string> matched;
            for (auto &q : queryTFIDF)
                if (whereContained[q.first].count(docId)) matched.push_back(q.first);

            cout << " - " << fileNames[docId]  << " -> Cosine similarity: " << scores[i].second  << " [matches: ";
            for (int j = 0; j < (int)matched.size(); j++) {
                if (j) cout << ", ";
                cout << matched[j];
            }
            cout << "]" << endl;

            if (!matched.empty())
                cout << "   " << makeSnippet(fileContents[docId], matched[0]) << endl;
        }
    }
    return 0;
}
