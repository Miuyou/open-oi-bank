#include <bits/stdc++.h>
using namespace std;
const int N = 300 + 10;
const int M = 5000 + 10;
const long long inf = 1LL << 60;
int n, m, s, x[M], y[M], w[M];
long long d[N];
bool check(int b)
{
    fill(d + 1, d + n + 1, inf);
    d[s] = 0;
    for (int i = 1; i <= n; ++i)
    {
        bool ok = true;
        for (int j = 1; j <= m; ++j)
        {
            if (d[x[j]] == inf)
                continue;
            long long t = d[x[j]] + w[j] + b;
            if (t < d[y[j]])
            {
                d[y[j]] = t;
                ok = false;
            }
        }
        if (ok)
            return true;
    }
    return false;
}
int main()
{
    cin >> n >> m >> s;
    for (int i = 1; i <= m; ++i)
        cin >> x[i] >> y[i] >> w[i];
    int l = 0, r = 1000000000;
    while (l < r)
    {
        int mid = (l + r) / 2;
        if (check(mid))
            r = mid;
        else
            l = mid + 1;
    }
    cout << l;
}
