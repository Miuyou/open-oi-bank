#include <bits/stdc++.h>
using namespace std;
struct Part
{
    int from;
    bool added;
};
vector<Part> parts;
vector<long long> finish;
long long total;

void put(int start, int len, bool added)
{
    if (!len)
        return;
    total += len;
    parts.push_back({start, added});
    finish.push_back(total);
}
int main()
{
    string s, p, t;
    cin >> s >> p >> t;
    if (t == "-")
        t.clear();
    int n = s.size(), m = p.size();
    vector<int> pi(m);
    for (int i = 1, j = 0; i < m; ++i)
    {
        while (j && p[j] != p[i])
            j = pi[j - 1];
        if (p[j] == p[i])
            ++j;
        pi[i] = j;
    }
    int start = 0, cnt = 0;
    for (int i = 0, j = 0; i < n; ++i)
    {
        while (j && p[j] != s[i])
            j = pi[j - 1];
        if (p[j] == s[i])
            ++j;
        if (j == m)
        {
            put(start, i + 1 - m - start, false);
            put(0, t.size(), true);
            ++cnt;
            start = i + 1;
            j = 0;
        }
    }
    put(start, n - start, false);
    cout << cnt << ' ' << total << '\n';
    int q;
    cin >> q;
    while (q--)
    {
        long long k;
        cin >> k;
        if (k > total)
        {
            cout << "END\n";
            continue;
        }
        int i = lower_bound(finish.begin(), finish.end(), k) - finish.begin();
        if (i)
            k -= finish[i - 1];
        Part v = parts[i];
        cout << (v.added ? t : s)[v.from + k - 1] << '\n';
    }
}
