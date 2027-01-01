#include <bits/stdc++.h>
using namespace std;
const int N = 300010, K = 19;
int f[K][N], c[N];
long long sum[N];
int jump(int x, int b)
{
    if (x <= b)
        return x;
    for (int t = K - 1; t >= 0; --t)
        if (f[t][x] > b)
            x = f[t][x];
    return f[0][x];
}
int main()
{
    int n, q;
    string s;
    cin >> n >> q >> s;
    s = " " + s;
    for (int i = 1; i <= n; ++i)
    {
        int j = 0;
        if (i > 1)
        {
            j = f[0][i - 1];
            while (j && s[j + 1] != s[i])
                j = f[0][j];
            if (s[j + 1] == s[i])
                ++j;
        }
        f[0][i] = j;
        c[i] = c[j] + 1;
        sum[i] = sum[j] + i;
        for (int t = 1; t < K; ++t)
            f[t][i] = f[t - 1][f[t - 1][i]];
    }
    while (q--)
    {
        int i, l, r;
        cin >> i >> l >> r;
        int a = max(1, (i - r + 1) / 2), b = (i - l) / 2;
        if (a > b)
        {
            cout << "0 0\n";
            continue;
        }
        int x = jump(f[0][i], b), y = jump(f[0][i], a - 1);
        int cnt = c[x] - c[y];
        cout << cnt << " " << 1LL * i * cnt - 2 * (sum[x] - sum[y]) << "\n";
    }
}
