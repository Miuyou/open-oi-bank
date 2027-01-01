#include <bits/stdc++.h>
using namespace std;
int m, n, a[6][18], col[6], p[6];
long long det(int k)
{
    long long sum = 0;
    iota(p + 1, p + m + 1, 1);
    do
    {
        long long v = 1;
        for (int i = 1; i <= m; ++i)
        {
            v *= a[i][p[i] == k ? n + 1 : col[p[i]]];
            for (int j = 1; j < i; ++j)
                if (p[j] > p[i])
                    v = -v;
        }
        sum += v;
    } while (next_permutation(p + 1, p + m + 1));
    return sum;
}
int cnt;
set<vector<tuple<int, long long, long long>>> seen;
void check()
{
    long long d = det(0);
    if (!d)
        return;
    vector<tuple<int, long long, long long>> v;
    for (int i = 1; i <= m; ++i)
    {
        long long t = det(i);
        if (!t)
            continue;
        if ((d < 0) != (t < 0))
            return;
        long long g = gcd(t, d);
        v.emplace_back(col[i], abs(t) / g, abs(d) / g);
    }
    ++cnt;
    seen.insert(v);
}
void dfs(int k, int last)
{
    if (k > m)
    {
        check();
        return;
    }
    for (int i = last + 1; i <= n - m + k; ++i)
    {
        col[k] = i;
        dfs(k + 1, i);
    }
}
int main()
{
    cin >> m >> n;
    for (int i = 1; i <= m; ++i)
        for (int j = 1; j <= n + 1; ++j)
            cin >> a[i][j];
    dfs(1, 0);
    cout << cnt << " " << seen.size();
}
