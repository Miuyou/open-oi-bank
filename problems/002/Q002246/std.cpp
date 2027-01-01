#include <bits/stdc++.h>
using namespace std;
const long long inf = 1000000000000000000LL;
long long c[2010][2010];
int main()
{
    int n, k;
    long long p;
    cin >> n >> k >> p;
    c[0][0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        c[i][0] = 1;
        for (int j = 1; j <= min(i, k); ++j)
            c[i][j] = min(inf, c[i - 1][j] + c[i - 1][j - 1]);
    }
    if (c[n][k] < p)
    {
        cout << -1;
        return 0;
    }
    for (int i = 1; i <= n && k; ++i)
    {
        long long x = c[n - i][k - 1];
        if (p > x)
            p -= x;
        else
        {
            k--;
            cout << i << (k ? ' ' : '\n');
        }
    }
}
