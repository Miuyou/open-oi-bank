#include <bits/stdc++.h>
using namespace std;
const int N = 1500 + 10;
long long a[N][N], b[N][N], c[N][N];
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    while (q--)
    {
        int x, l, r, k, w;
        cin >> x >> l >> r >> k >> w;
        a[x][l] -= w;
        a[x + k][l] += w;
        a[x][r + 1] -= w;
        a[x + k][r + 1] += w;
        b[x][l + 1] += w;
        b[x + k][l + k + 1] -= w;
        c[x][r] += w;
        c[x + k][r - k] -= w;
    }
    for (int i = 1; i <= n; ++i)
    {
        long long sum = 0;
        for (int j = 1; j <= m; ++j)
        {
            a[i][j] += a[i - 1][j];
            b[i][j] += b[i - 1][j - 1];
            c[i][j] += c[i - 1][j + 1];
            sum += a[i][j] + b[i][j] + c[i][j];
            printf("%lld%c", sum, j == m ? '\n' : ' ');
        }
    }
}
