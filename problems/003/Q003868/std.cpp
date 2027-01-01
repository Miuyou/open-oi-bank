#include <bits/stdc++.h>
using namespace std;
const int N = 200005;
long long s[N], f[2][N], b[N];
int q[N];
long long val(int i, long long x)
{
    return s[i] * x + b[i];
}
bool bad(int i, int j, int k)
{
    return (__int128)(b[i] - b[j]) * (s[k] - s[j]) >= (__int128)(b[j] - b[k]) * (s[j] - s[i]);
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        s[i] = s[i - 1] + x;
    }
    int u = 0;
    for (int k = 2; k <= m; ++k)
    {
        int l = 0, r = 0;
        for (int i = k; i <= n; ++i)
        {
            int j = i - 1;
            b[j] = f[u][j] - s[j] * s[j];
            while (l + 1 < r && bad(q[r - 2], q[r - 1], j))
                --r;
            q[r++] = j;
            while (l + 1 < r && val(q[l + 1], s[i]) >= val(q[l], s[i]))
                ++l;
            f[u ^ 1][i] = val(q[l], s[i]);
        }
        u ^= 1;
    }
    cout << f[u][n];
}
