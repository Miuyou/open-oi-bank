#include <bits/stdc++.h>
using namespace std;
const int N = 100005;
struct Node
{
    int t, c;
} a[N];
int n, p[N];
pair<long long, int> f[N];
bool cmp(Node x, Node y)
{
    return x.t < y.t;
}
pair<long long, int> solve(long long x)
{
    for (int i = 1; i <= n; ++i)
    {
        auto t = f[p[i]];
        t.first += a[i].c - x;
        --t.second;
        f[i] = min(f[i - 1], t);
    }
    return f[n];
}
int main()
{
    int k, d;
    cin >> n >> k >> d;
    long long s = 0;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i].t >> a[i].c;
        s += abs(a[i].c);
    }
    sort(a + 1, a + n + 1, cmp);
    for (int i = 1, j = 0; i <= n; ++i)
    {
        while (j + 1 < i && a[j + 1].t + d <= a[i].t)
            ++j;
        p[i] = j;
    }
    long long l = -2 * s, r = 2 * s;
    if (-solve(r).second < k)
    {
        cout << "Impossible";
        return 0;
    }
    while (l < r)
    {
        long long m = l + (r - l) / 2;
        if (-solve(m).second >= k)
            r = m;
        else
            l = m + 1;
    }
    cout << solve(l).first + k * l;
}
