#include <bits/stdc++.h>
using namespace std;
int a[7][7], p[7];
int n;
bool independent(int t)
{
    __int128 w[7][7] = {};
    for (int i = 1; i <= t; ++i)
        for (int j = 1; j <= n; ++j)
            w[i][j] = a[i][j];
    __int128 last = 1;
    int k = 0;
    for (int j = 1; j <= n; ++j)
    {
        int h = k + 1;
        while (h <= t && !w[h][j])
            ++h;
        if (h > t)
            continue;
        ++k;
        swap(w[h], w[k]);
        // 无分数消元，分母是上一个主元，整除后仍是子式。
        for (int i = k + 1; i <= t; ++i)
            for (int l = j + 1; l <= n; ++l)
                w[i][l] = (w[i][l] * w[k][j] - w[i][j] * w[k][l]) / last;
        last = w[k][j];
    }
    return k == t;
}
int main()
{
    int m, k = 0;
    cin >> m >> n;
    for (int i = 1; i <= n; ++i)
        cin >> p[i];
    while (m--)
    {
        int s = 0, b;
        for (int j = 1; j <= n; ++j)
        {
            cin >> a[k + 1][j];
            s += a[k + 1][j] * p[j];
        }
        cin >> b;
        if (s > b)
        {
            cout << "OUT";
            return 0;
        }
        if (s == b && k < n && independent(k + 1))
            ++k;
    }
    cout << (k == n ? "VERTEX" : "MID");
}
