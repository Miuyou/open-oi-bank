#include <bits/stdc++.h>
using namespace std;
struct node
{
    int x, len, p, c;
    bool operator<(const node &b) const
    {
        return x < b.x;
    }
} a[105];
long long f[2][100005], v[100005];
int q[100005];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
        cin >> a[i].x >> a[i].len >> a[i].p >> a[i].c;
    sort(a + 1, a + m + 1);
    for (int i = 1; i <= m; ++i)
    {
        auto [x, len, p, c] = a[i];
        int b = i & 1, l = 0, r = 0;
        for (int k = 0; k < x; ++k)
        {
            v[k] = f[b ^ 1][k] - 1LL * p * k;
            while (l < r && v[q[r - 1]] <= v[k])
                --r;
            q[r++] = k;
        }
        for (int j = 1; j <= n; ++j)
        {
            f[b][j] = max(f[b][j - 1], f[b ^ 1][j]);
            if (j < x)
                continue;
            while (l < r && q[l] < j - len)
                ++l;
            if (l < r)
                f[b][j] = max(f[b][j], v[q[l]] + 1LL * p * j - c);
        }
    }
    cout << f[m & 1][n];
}
