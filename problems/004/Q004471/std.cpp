#include <bits/stdc++.h>
using namespace std;
int a[200010], b[200010];
long long best = LLONG_MIN, cnt;
void put(long long x, long long c)
{
    if (x > best)
        best = x, cnt = c;
    else if (x == best)
        cnt += c;
}
void calc(int u, int du, int n, int v, int dv, int m, bool eq)
{
    int j = 0, h = 0, c = 0;
    long long s = 0, t = 0, mx = LLONG_MIN;
    for (int i = 0; i < n; ++i)
    {
        int p = u + du * i;
        h = max(h, b[p]);
        s += a[p];
        while (j < m)
        {
            int q = v + dv * j;
            if (b[q] > h || (!eq && b[q] == h))
                break;
            t += a[q];
            if (t > mx)
                mx = t, c = 1;
            else if (t == mx)
                ++c;
            ++j;
        }
        if (c)
            put(s - h + mx, c);
    }
}
void solve(int l, int r)
{
    if (l == r)
    {
        put(1LL * a[l] - b[l], 1);
        return;
    }
    int m = (l + r) / 2;
    solve(l, m);
    solve(m + 1, r);
    calc(m, -1, m - l + 1, m + 1, 1, r - m, true);
    calc(m + 1, 1, r - m, m, -1, m - l + 1, false);
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
        cin >> b[i];
    solve(1, n);
    cout << best << " " << cnt;
}
