#include <bits/stdc++.h>
using namespace std;
const int N = 1000010;
int p[N], mn[N], cnt, a[N];
void init(int n)
{
    for (int i = 2; i <= n; ++i)
    {
        if (!mn[i])
            mn[i] = p[++cnt] = i;
        for (int j = 1; j <= cnt && p[j] <= mn[i] && p[j] <= n / i; ++j)
            mn[i * p[j]] = p[j];
    }
}
long long val[N];
int main()
{
    int n, g = 0, m = 1;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        g = gcd(g, a[i]);
        m = max(m, a[i]);
    }
    init(m / g);
    long long tot = 0, ans = 0;
    for (int i = 1, w; i <= n; ++i)
    {
        cin >> w;
        tot += w;
        int x = a[i] / g;
        while (x > 1)
        {
            int d = mn[x];
            val[d] += w;
            ans = max(ans, val[d]);
            while (x % d == 0)
                x /= d;
        }
    }
    cout << (ans ? tot - ans : -1);
}
