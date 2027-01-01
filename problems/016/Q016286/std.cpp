#include <bits/stdc++.h>
using namespace std;
const int N = 100010, K = 17;
long long s[N], a[K][N], b[K][N];
int lg[N];
int main()
{
    int n, q;
    long long h;
    cin >> n >> q >> h;
    for (int i = 1; i <= n; ++i)
    {
        long long x, u, v;
        cin >> x >> u >> v;
        s[i] = s[i - 1] + x;
        a[0][i] = u - s[i];
        b[0][i] = v - s[i];
        if (i > 1)
            lg[i] = lg[i / 2] + 1;
    }
    for (int j = 1; j < K; ++j)
    {
        int d = 1 << (j - 1);
        for (int i = 1; i + 2 * d - 1 <= n; ++i)
        {
            a[j][i] = max(a[j - 1][i], a[j - 1][i + d]);
            b[j][i] = min(b[j - 1][i], b[j - 1][i + d]);
        }
    }
    while (q--)
    {
        int l, r;
        cin >> l >> r;
        int j = lg[r - l + 1], p = r - (1 << j) + 1;
        long long x = max(0LL, s[l - 1] + max(a[j][l], a[j][p]));
        long long y = min(h, s[l - 1] + min(b[j][l], b[j][p]));
        if (x > y)
            cout << "-1 0\n";
        else
            cout << x << " " << y - x + 1 << "\n";
    }
}
