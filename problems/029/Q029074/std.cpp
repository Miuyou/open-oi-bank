#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int c[N];
int main()
{
    int n, m, x;
    cin >> n >> m >> x;
    for (int i = 1; i <= n; ++i)
    {
        int t;
        cin >> t;
        if (!c[t])
            c[t] = i;
    }
    int lo = 1, hi = 1;
    long long p = 0, q = 0;
    for (int t = 1; t <= m; ++t)
    {
        long long w;
        cin >> w;
        if (!c[t])
            c[t] = n;
        if (c[t] < c[lo])
            lo = t;
        if (c[t] > c[hi])
            hi = t;
        p += w * c[t];
        q += w;
    }
    long long d = gcd(p, q);
    cout << c[x] << "\n";
    cout << lo << " " << c[lo] << " " << hi << " " << c[hi] << "\n";
    cout << p / d << " " << q / d << "\n";
}
