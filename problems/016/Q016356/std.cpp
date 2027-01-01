#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
long long p[2 * N], l[N], r[N];
int ans[N];
set<int> a, b;
int take(set<int> &s, long long x, long long y)
{
    if (s.empty())
        return 0;
    int u = *s.begin(), v = *s.rbegin();
    if (p[u] < x)
    {
        s.erase(u);
        return u;
    }
    if (p[v] > y)
    {
        s.erase(v);
        return v;
    }
    return 0;
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int d;
        cin >> d >> l[i] >> r[i];
        p[i + 1] = p[i] + d;
        ans[i] = n;
    }
    for (int i = 1; i < n; ++i)
        p[n + i] = p[n + 1] + p[i];
    for (int i = 1; i < 2 * n; ++i)
    {
        if (i <= n)
            a.insert(i);
        else
        {
            a.erase(i - n);
            b.erase(i - n);
        }
        int k = (i - 1) % n + 1;
        long long x = p[i] - r[k], y = p[i] - l[k];
        while (int s = take(b, x, y))
            ans[s] = i - s;
        while (int s = take(a, x, y))
            b.insert(s);
    }
    for (int i = 1; i <= n; ++i)
        cout << ans[i] << (i == n ? "\n" : " ");
}
