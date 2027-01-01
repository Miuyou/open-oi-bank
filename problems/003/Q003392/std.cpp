#include <bits/stdc++.h>
using namespace std;
char s[25];
long long f[20][20];
int main()
{
    int d, k;
    cin >> s >> d >> k;
    int n = strlen(s);
    f[0][0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 0; j <= i; ++j)
        {
            f[i][j] = 9 * f[i - 1][j];
            if (j)
                f[i][j] += f[i - 1][j - 1];
        }
    }
    long long ans = 0;
    int cnt = 0;
    for (int i = 0; i < n; ++i)
    {
        int x = s[i] - '0';
        for (int y = 0; y < x; ++y)
        {
            int t = k - cnt - (y == d);
            if (t >= 0 && t < n - i)
                ans += f[n - i - 1][t];
        }
        cnt += (x == d);
    }
    cout << ans + (cnt == k);
}
