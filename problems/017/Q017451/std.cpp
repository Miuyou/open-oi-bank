#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
int f[60][N];
int main()
{
    int n, r, q;
    cin >> n >> r >> q;
    int tot = 0;
    for (int j = 1; j <= r; ++j)
    {
        if (j & 1)
        {
            for (int x = j; x <= n; x += r)
                f[0][++tot] = x;
        }
        else
        {
            for (int x = j + (n - j) / r * r; x >= j; x -= r)
                f[0][++tot] = x;
        }
    }
    for (int i = 1; i < 60; ++i)
        for (int j = 1; j <= n; ++j)
            f[i][j] = f[i - 1][f[i - 1][j]];
    while (q--)
    {
        long long t;
        int k;
        cin >> t >> k;
        for (int i = 0; i < 60; ++i)
            if (t >> i & 1)
                k = f[i][k];
        cout << k << "\n";
    }
}
