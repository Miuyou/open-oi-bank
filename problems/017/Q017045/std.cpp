#include <bits/stdc++.h>
using namespace std;
const int N = 160100;
int x[2010], w[2010], s[N], p[N], v[N], f[2][N];
int n, l, d, k, m;
void add(int a)
{
    for (long long t = a; t <= l - d + 1 && t < a + 1LL * k * d; t += d)
        if (t >= 1)
            s[++m] = t;
}
int main()
{
    cin >> n >> l >> d >> k;
    add(1);
    for (int i = 1; i <= n; ++i)
    {
        cin >> x[i] >> w[i];
        add(x[i] + 1);
        add(x[i] - d + 1);
    }
    sort(s + 1, s + m + 1);
    m = unique(s + 1, s + m + 1) - s - 1;
    int a = 1, b = 1, j = 0, sum = 0;
    for (int i = 1; i <= m; ++i)
    {
        while (b <= n && x[b] < s[i] + d)
            sum += w[b++];
        while (a <= n && x[a] < s[i])
            sum -= w[a++];
        while (s[j + 1] + d <= s[i])
            ++j;
        v[i] = sum;
        p[i] = j;
    }
    for (int t = 1; t <= k; ++t)
    {
        int u = t % 2;
        for (int i = 1; i <= m; ++i)
            f[u][i] = max(f[u][i - 1], f[1 - u][p[i]] + v[i]);
    }
    cout << f[k % 2][m];
}
