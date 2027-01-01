#include <bits/stdc++.h>
using namespace std;
const int N = 31, inf = 1000000001;
int a[N][2 * N], best[N][N][4];
long long ans[N][N];
int main()
{
    int d, n, q;
    cin >> d >> n >> q;
    for (int i = 0; i < d; ++i)
    {
        string s;
        cin >> s;
        for (int j = 0; j < d; ++j)
            a[i][j] = s[j] - '0';
        a[i][i + d] = 1;
    }
    for (int i = 0; i < d; ++i)
    {
        int t = i;
        while (!a[t][i])
            ++t;
        swap(a[t], a[i]);
        int h = a[i][i];
        for (int j = 0; j < 2 * d; ++j)
            a[i][j] = a[i][j] * h % 3;
        for (int k = 0; k < d; ++k)
        {
            if (k == i)
                continue;
            h = a[k][i];
            for (int j = 0; j < 2 * d; ++j)
                a[k][j] = (a[k][j] + 6 - h * a[i][j]) % 3;
        }
    }
    for (int i = 0; i < d; ++i)
    {
        for (int j = i + 1; j < d; ++j)
            fill(best[i][j], best[i][j] + 4, inf);
    }
    for (int t = 0; t < n; ++t)
    {
        int c, x[N]{};
        string s;
        cin >> c >> s;
        for (int i = 0; i < d; ++i)
        {
            for (int j = 0; j < d; ++j)
                x[i] += (s[j] - '0') * a[j][d + i];
            x[i] %= 3;
        }
        for (int i = 0; i < d; ++i)
        {
            for (int j = i + 1; j < d; ++j)
            {
                if (!x[i] && !x[j])
                    continue;
                int h = x[i] ? x[i] * x[j] % 3 : 3;
                best[i][j][h] = min(best[i][j][h], c);
            }
        }
    }
    for (int i = 0; i < d; ++i)
    {
        for (int j = i + 1; j < d; ++j)
        {
            long long res = LLONG_MAX;
            for (int u = 0; u < 4; ++u)
            {
                for (int v = u + 1; v < 4; ++v)
                {
                    if (best[i][j][u] == inf || best[i][j][v] == inf)
                        continue;
                    res = min(res, 1LL * best[i][j][u] + best[i][j][v]);
                }
            }
            ans[i][j] = res == LLONG_MAX ? -1 : res;
        }
    }
    while (q--)
    {
        int l, r;
        cin >> l >> r;
        cout << ans[l - 1][r - 1] << "\n";
    }
}
