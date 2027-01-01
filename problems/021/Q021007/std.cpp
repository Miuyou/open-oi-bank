#include <bits/stdc++.h>
using namespace std;
const int N = 500010;
long long lo[N], hi[N], best, start;
int cnt;
void check(long long x, long long y)
{
    if (y - x > best)
    {
        best = y - x;
        cnt = 1;
        start = x;
    }
    else if (y - x == best)
    {
        ++cnt;
        start = min(start, x);
    }
}
int main()
{
    int n;
    long long m;
    cin >> n >> m;
    long long w = (m + n - 1) / n;
    fill(lo, lo + n, m);
    for (int i = 1; i <= n; ++i)
    {
        long long t;
        cin >> t;
        int j = t / w;
        lo[j] = min(lo[j], t);
        hi[j] = max(hi[j], t);
    }
    long long first = -1, last = 0;
    for (int j = 0; j < n; ++j)
    {
        if (lo[j] == m)
            continue;
        if (first == -1)
            first = lo[j];
        else
            check(last, lo[j]);
        last = hi[j];
    }
    check(last, first + m);
    cout << best << " " << cnt << " " << start;
}
