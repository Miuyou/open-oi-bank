#include <bits/stdc++.h>
using namespace std;
const int N = 205;
int n, a[N][N], b[N][N * 2], c[N][N];
bool calc(int m, int w)
{
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= n; ++j)
        {
            b[i][j] = a[i][j] % m;
            b[i][n + j] = i == j;
        }
    }
    for (int j = 1; j <= n; ++j)
    {
        int p = j;
        while (p <= n && gcd(b[p][j], m) != 1)
            ++p;
        if (p > n)
            return false;
        swap(b[p], b[j]);
        int t = 1;
        while (t * b[j][j] % m != 1)
            ++t;
        for (int k = j; k <= 2 * n; ++k)
            b[j][k] = b[j][k] * t % m;
        for (int i = 1; i <= n; ++i)
        {
            if (i == j)
                continue;
            int x = b[i][j];
            for (int k = j; k <= 2 * n; ++k)
                b[i][k] = (b[i][k] - x * b[j][k] % m + m) % m;
        }
    }
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            c[i][j] += w * b[i][j + n];
    return true;
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            cin >> a[i][j];
    if (!calc(3, 4) || !calc(4, 9))
    {
        cout << "NONE";
        return 0;
    }
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            cout << c[i][j] % 12 << (j == n ? '\n' : ' ');
}
