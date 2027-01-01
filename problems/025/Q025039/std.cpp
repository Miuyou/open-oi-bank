#include <bits/stdc++.h>
using namespace std;
const int N = 100000 + 10;
int a[N], b[N], cnt;
long long x[N], y[N], len, best;

void put(int d, long long t)
{
    if (!t)
        return;
    if (d)
    {
        len += t;
    }
    else if (len)
    {
        if (len > best)
            best = len, cnt = 1;
        else if (len == best)
            ++cnt;
        len = 0;
    }
}

int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> a[i] >> x[i];
    for (int i = 1; i <= m; ++i)
        cin >> b[i] >> y[i];
    x[n + 1] = y[m + 1] = 1LL << 60;
    int i = 1, j = 1, c = 0;
    while (i <= n || j <= m)
    {
        long long t = min(x[i], y[j]);
        int v = a[i] + b[j];
        put((v + c) % 2, 1);
        c = (v + c) / 2;
        put((v + c) % 2, t - 1);
        x[i] -= t;
        y[j] -= t;
        if (!x[i])
            ++i;
        if (!y[j])
            ++j;
    }
    put(c, 1);
    put(0, 1);
    cout << best << ' ' << cnt << '\n';
}
