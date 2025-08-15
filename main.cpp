#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <chrono>
#include <iomanip>

long long editDistanceRecursive(const std::string &s, const std::string &t)
{
    if (s.empty())
        return t.length();
    if (t.empty())
        return s.length();
    if (s.back() == t.back())
    {
        return editDistanceRecursive(s.substr(0, s.length() - 1), t.substr(0, t.length() - 1));
    }
    return 1 + std::min(editDistanceRecursive(s.substr(0, s.length() - 1), t),
                        editDistanceRecursive(s, t.substr(0, t.length() - 1)));
}

long long editDistanceMemoHelper(const std::string &s, const std::string &t, int m, int n, std::vector<std::vector<long long>> &memo)
{
    if (m == 0)
        return n;
    if (n == 0)
        return m;
    if (memo[m][n] != -1)
        return memo[m][n];
    if (s[m - 1] == t[n - 1])
    {
        memo[m][n] = editDistanceMemoHelper(s, t, m - 1, n - 1, memo);
    }
    else
    {
        memo[m][n] = 1 + std::min(editDistanceMemoHelper(s, t, m - 1, n, memo),
                                  editDistanceMemoHelper(s, t, m, n - 1, memo));
    }
    return memo[m][n];
}

long long editDistanceMemo(const std::string &s, const std::string &t)
{
    int m = s.length();
    int n = t.length();
    std::vector<std::vector<long long>> memo(m + 1, std::vector<long long>(n + 1, -1));
    return editDistanceMemoHelper(s, t, m, n, memo);
}

long long editDistanceDP(const std::string &s, const std::string &t)
{
    int m = s.length();
    int n = t.length();
    std::vector<std::vector<long long>> dp(m + 1, std::vector<long long>(n + 1));
    for (int i = 0; i <= m; ++i)
    {
        for (int j = 0; j <= n; ++j)
        {
            if (i == 0)
                dp[i][j] = j;
            else if (j == 0)
                dp[i][j] = i;
            else if (s[i - 1] == t[j - 1])
                dp[i][j] = dp[i - 1][j - 1];
            else
                dp[i][j] = 1 + std::min(dp[i - 1][j], dp[i][j - 1]);
        }
    }
    return dp[m][n];
}

long long editDistanceDPOptimized(const std::string &s1, const std::string &s2)
{
    int m = s1.length();
    int n = s2.length();
    if (m < n)
        return editDistanceDPOptimized(s2, s1);
    std::vector<long long> prev(n + 1), curr(n + 1);
    for (int j = 0; j <= n; ++j)
        prev[j] = j;
    for (int i = 1; i <= m; ++i)
    {
        curr[0] = i;
        for (int j = 1; j <= n; ++j)
        {
            if (s1[i - 1] == s2[j - 1])
                curr[j] = prev[j - 1];
            else
                curr[j] = 1 + std::min(prev[j], curr[j - 1]);
        }
        prev = curr;
    }
    return prev[n];
}

void runTestCases()
{
    std::vector<std::pair<std::string, std::string>> test_pairs = {
        {"abac", "abc"}, {"abc", "abac"}, {"saturday", "sunday"}, {"sunday", "saturday"}, {"abac", "saturday"}, {"saturday", "abac"}, {"abac", "sunday"}, {"sunday", "abac"}, {"abc", "saturday"}, {"saturday", "abc"}, {"abc", "sunday"}, {"sunday", "abc"}};
    std::vector<long long> expected = {1, 1, 4, 4, 8, 8, 8, 8, 9, 9, 7, 7};
    for (size_t i = 0; i < test_pairs.size(); ++i)
    {
        const auto &[s1, s2] = test_pairs[i];
        std::cout << "Test " << std::setw(2) << i + 1 << ": \"" << s1 << "\", \"" << s2 << "\"\n";
        long long rec = (s1.length() + s2.length() < 16) ? editDistanceRecursive(s1, s2) : -1;
        long long memo = editDistanceMemo(s1, s2);
        long long dp = editDistanceDP(s1, s2);
        long long dp_opt = editDistanceDPOptimized(s1, s2);
        std::cout << "  Esperado: " << expected[i] << "\n";
        if (rec != -1)
            std::cout << "  Recursivo: " << rec << (rec == expected[i] ? " (OK)\n" : " (ERROR)\n");
        else
            std::cout << "  Recursivo: omitido\n";
        std::cout << "  Memoizado: " << memo << (memo == expected[i] ? " (OK)\n" : " (ERROR)\n");
        std::cout << "  DP:        " << dp << (dp == expected[i] ? " (OK)\n" : " (ERROR)\n");
        std::cout << "  DP Opt:    " << dp_opt << (dp_opt == expected[i] ? " (OK)\n" : " (ERROR)\n");
        std::cout << "----------------------------------------\n";
    }
}

// Texto 1: "Orgullo y Prejuicio"
const std::string text1 = "It is a truth universally acknowledged, that a single man in possession of a good fortune must be in want of a wife. However little known the feelings or views of such a man may be on his first entering a neighbourhood, this truth is so well fixed in the minds of the surrounding families, that he is considered as the rightful property of some one or other of their daughters. \"My dear Mr. Bennet,\" said his lady to him one day, \"have you heard that Netherfield Park is let at last?\"";

// Texto 2: "Frankenstein"
const std::string text2 = "I am by birth a Genevese, and my family is one of the most distinguished of that republic. My ancestors had been for many years counsellors and syndics, and my father had filled several public situations with honour and reputation. He was respected by all who knew him for his integrity and indefatigable attention to public business. He passed his younger days perpetually occupied by the affairs of his country; a variety of circumstances had prevented his marrying early, nor was it until the decline of life that he became a husband and the father of a family.";

// Texto 3: "Drácula"
const std::string text3 = "We left in pretty good time, and came after nightfall to Klausenburgh. Here I stopped for the night at the Hotel Royale. I had for dinner, or rather supper, a chicken done up some way with red pepper, which was very good but thirsty. (_Mem._, get recipe for Mina.) I asked the waiter, and he said it was called \"paprika hendl,\" and that, as it was a national dish, I should be able to get it anywhere along the Carpathians. I found my smattering of German very useful here; indeed, I don't know how I should be able to get on without it.";

// Texto 4: "Moby Dick"
const std::string text4 = "Call me Ishmael. Some years ago—never mind how long precisely—having little or no money in my purse, and nothing particular to interest me on shore, I thought I would sail about a little and see the watery part of the world. It is a way I have of driving off the spleen and regulating the circulation. Whenever I find myself growing grim about the mouth; whenever it is a damp, drizzly November in my soul";
void runExperimentation()
{
    std::vector<std::pair<std::string, const std::string &>> texts = {
        {"T1", text1}, {"T2", text2}, {"T3", text3}, {"T4", text4}};
    std::cout << std::left << std::setw(25) << "Par de Textos"
              << std::setw(18) << "Algoritmo"
              << std::setw(12) << "Distancia"
              << std::setw(12) << "Tiempo (ms)\n";
    std::cout << std::string(70, '-') << "\n";
    for (size_t i = 0; i < texts.size(); ++i)
    {
        for (size_t j = i + 1; j < texts.size(); ++j)
        {
            auto &[nameA, A] = texts[i];
            auto &[nameB, B] = texts[j];
            std::string name = nameA + " vs " + nameB;

            auto t0 = std::chrono::high_resolution_clock::now();
            long long d1 = editDistanceMemo(A, B);
            auto t1 = std::chrono::high_resolution_clock::now();
            std::chrono::duration<double, std::milli> dt1 = t1 - t0;

            auto t2 = std::chrono::high_resolution_clock::now();
            long long d2 = editDistanceDP(A, B);
            auto t3 = std::chrono::high_resolution_clock::now();
            std::chrono::duration<double, std::milli> dt2 = t3 - t2;

            auto t4 = std::chrono::high_resolution_clock::now();
            long long d3 = editDistanceDPOptimized(A, B);
            auto t5 = std::chrono::high_resolution_clock::now();
            std::chrono::duration<double, std::milli> dt3 = t5 - t4;

            std::cout << std::setw(25) << name << std::setw(18) << "Memoizado" << std::setw(12) << d1 << std::setw(12) << std::fixed << std::setprecision(4) << dt1.count() << "\n";
            std::cout << std::setw(25) << "" << std::setw(18) << "DP" << std::setw(12) << d2 << std::setw(12) << std::fixed << std::setprecision(4) << dt2.count() << "\n";
            std::cout << std::setw(25) << "" << std::setw(18) << "DP Opt." << std::setw(12) << d3 << std::setw(12) << std::fixed << std::setprecision(4) << dt3.count() << "\n";
            std::cout << std::string(70, '-') << "\n";
        }
    }
}

int main()
{
    runTestCases();
    runExperimentation();
    return 0;
}
