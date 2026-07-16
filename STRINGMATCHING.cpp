#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>

using namespace std;

// ---------------- Naive Search ----------------
pair<vector<int>, int> naiveSearch(string text, string pattern) {
    int n = text.length();
    int m = pattern.length();
    vector<int> matches;
    int comparisons = 0;

    for (int i = 0; i <= n - m; i++) {
        int j = 0;
        while (j < m) {
            comparisons++;
            if (text[i + j] != pattern[j])
                break;
            j++;
        }
        if (j == m)
            matches.push_back(i);
    }

    return {matches, comparisons};
}

// ---------------- Compute LPS ----------------
vector<int> computeLPS(string pattern) {
    int m = pattern.length();
    vector<int> lps(m, 0);

    int len = 0;
    int i = 1;

    while (i < m) {
        if (pattern[i] == pattern[len]) {
            len++;
            lps[i] = len;
            i++;
        }
        else if (len != 0) {
            len = lps[len - 1];
        }
        else {
            lps[i] = 0;
            i++;
        }
    }

    return lps;
}

// ---------------- KMP Search ----------------
pair<vector<int>, int> kmpSearch(string text, string pattern) {
    int n = text.length();
    int m = pattern.length();

    vector<int> lps = computeLPS(pattern);
    vector<int> matches;
    int comparisons = 0;

    int i = 0, j = 0;

    while (i < n) {
        comparisons++;

        if (pattern[j] == text[i]) {
            i++;
            j++;
        }

        if (j == m) {
            matches.push_back(i - j);
            j = lps[j - 1];
        }
        else if (i < n && pattern[j] != text[i]) {
            if (j != 0)
                j = lps[j - 1];
            else
                i++;
        }
    }

    return {matches, comparisons};
}

// ---------------- Rabin-Karp ----------------
pair<vector<int>, int> rabinKarp(string text, string pattern, int q = 101) {
    int n = text.length();
    int m = pattern.length();

    int d = 256;
    int h = 1;

    for (int i = 0; i < m - 1; i++)
        h = (h * d) % q;

    int pHash = 0, tHash = 0;
    vector<int> matches;
    int comparisons = 0;

    for (int i = 0; i < m; i++) {
        pHash = (d * pHash + pattern[i]) % q;
        tHash = (d * tHash + text[i]) % q;
    }

    for (int s = 0; s <= n - m; s++) {

        if (pHash == tHash) {
            int k;
            for (k = 0; k < m; k++) {
                comparisons++;
                if (text[s + k] != pattern[k])
                    break;
            }
            if (k == m)
                matches.push_back(s);
        }

        if (s < n - m) {
            tHash = (d * (tHash - text[s] * h) + text[s + m]) % q;
            if (tHash < 0)
                tHash += q;
        }
    }

    return {matches, comparisons};
}

// ---------------- Main ----------------
int main() {

    string text, pattern;

    cout << "Enter the text: ";
    cin >> text;

    cout << "Enter the pattern: ";
    cin >> pattern;

    auto naive = naiveSearch(text, pattern);
    auto kmp = kmpSearch(text, pattern);
    auto rk = rabinKarp(text, pattern);

    cout << "\nNaive Search" << endl;
    if (naive.first.empty())
        cout << "Pattern not found";
    else {
        cout << "Pattern found at indices: ";
        for (int x : naive.first)
            cout << x << " ";
    }
    cout << "\nComparisons: " << naive.second << endl;

    cout << "\nKMP Search" << endl;
    if (kmp.first.empty())
        cout << "Pattern not found";
    else {
        cout << "Pattern found at indices: ";
        for (int x : kmp.first)
            cout << x << " ";
    }
    cout << "\nComparisons: " << kmp.second << endl;

    cout << "\nRabin-Karp Search" << endl;
    if (rk.first.empty())
        cout << "Pattern not found";
    else {
        cout << "Pattern found at indices: ";
        for (int x : rk.first)
            cout << x << " ";
    }
    cout << "\nComparisons: " << rk.second << endl;

    return 0;
}