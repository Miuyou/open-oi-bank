#include <bits/stdc++.h>
using namespace std;
int pos[500010], pre[3][500010];
long long ans[3];
int id(char c)
{
    if (c == 'R')
        return 0;
    return c == 'G' ? 1 : 2;
}
int countc(int c, int l, int len)
{
    return pre[c][l + len] - pre[c][l];
}
int main()
{
    string a, b;
    int x, y;
    long long t;
    cin >> a >> b >> x >> y >> t;
    int n = a.size(), m = b.size(), g = gcd(n, m), d = m / g;
    int tot = 0;
    for (int i = 0; i < g; ++i)
    {
        int j = i;
        for (int k = 0; k < d; ++k)
        {
            pos[j] = tot;
            int c = id(b[(j + y - 1) % m]);
            ++pre[c][++tot];
            j = (j + n) % m;
        }
    }
    for (int c = 0; c < 3; ++c)
        for (int j = 1; j <= m; ++j)
            pre[c][j] += pre[c][j - 1];
    for (int i = 0; i < n && i < t; ++i)
    {
        int c = id(a[(i + x - 1) % n]);
        long long num = (t - 1 - i) / n + 1;
        int p = pos[i % m], l = p / d * d;
        int r = num % d, k = min(r, l + d - p);
        ans[c] += num / d * countc(c, l, d);
        ans[c] += countc(c, p, k) + countc(c, l, r - k);
    }
    cout << ans[0] << " " << ans[1] << " " << ans[2];
}
