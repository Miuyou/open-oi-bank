#include <bits/stdc++.h>
using namespace std;
const int N = 500010;
long long d[N];
void add(int l, int r, long long v)
{
    if (l > r)
        return;
    d[l] += v;
    d[r + 1] -= v;
}
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    int t = n - k + 1;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        long long w;
        cin >> x >> y >> w;
        int a = max(1, x - k + 1), b = min(t, x);
        int c = max(1, y - k + 1), e = min(t, y);
        add(a, b, w);
        add(c, e, w);
        add(max(a, c), min(b, e), -2 * w);
    }
    long long best = LLONG_MIN, s = 0;
    int pos = 0;
    for (int i = 1; i <= t; ++i)
    {
        s += d[i];
        if (s > best)
        {
            best = s;
            pos = i;
        }
    }
    cout << best << " " << pos;
}
