#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int c[N], p[N];
long long s[N];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> s[i];
        s[i] += s[i - 1];
    }
    for (int i = 1; i <= n; ++i)
        cin >> c[i];
    for (int i = 1; i < n; ++i)
        p[i] = p[i - 1] + (c[i] != c[i + 1]);
    while (q--)
    {
        int l, r;
        long long x, y;
        cin >> l >> r >> x >> y;
        int u = lower_bound(s + l, s + r, s[l - 1] + x) - s;
        int v = upper_bound(s + l, s + r, s[r] - y) - s;
        cout << (u < v ? p[v - 1] - p[u - 1] : 0) << "\n";
    }
}
