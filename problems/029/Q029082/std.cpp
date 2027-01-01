#include <bits/stdc++.h>
using namespace std;
const int N = 12 + 2;
int n;
char f[N][N], g[N][N], x[N];
bool value(char a[][N], int m)
{
    for (int i = 1; i <= m; ++i)
    {
        bool ok = true;
        for (int j = 1; j <= n; ++j)
            if (a[i][j] != '?' && a[i][j] != x[j])
            {
                ok = false;
                break;
            }
        if (ok)
            return true;
    }
    return false;
}
int main()
{
    int a, b;
    cin >> n >> a >> b;
    for (int i = 1; i <= a; ++i)
        cin >> (f[i] + 1);
    for (int i = 1; i <= b; ++i)
        cin >> (g[i] + 1);
    int total = 1;
    for (int i = 1; i <= n; ++i)
        total *= 2;
    for (int i = 0; i < total; ++i)
    {
        int t = i;
        for (int j = n; j >= 1; --j)
        {
            x[j] = char('0' + t % 2);
            t /= 2;
        }
        if (value(f, a) != value(g, b))
        {
            cout << (x + 1) << "\n";
            return 0;
        }
    }
    cout << "EQUAL\n";
}
