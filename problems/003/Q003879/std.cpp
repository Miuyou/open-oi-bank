#include <bits/stdc++.h>
using namespace std;
const int N = 2505;
long long f[N][N], s[N];
int p[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> s[i];
        s[i] += s[i - 1];
        p[i] = i;
    }
    for (int len = 2; len <= n; ++len)
    {
        for (int l = 1; l + len - 1 <= n; ++l)
        {
            int r = l + len - 1;
            long long best = 1LL << 60;
            for (int k = p[l]; k <= p[l + 1] && k < r; ++k)
            {
                long long v = f[l][k] + f[k + 1][r];
                if (v < best)
                    best = v, p[l] = k;
            }
            f[l][r] = best + s[r] - s[l - 1];
        }
    }
    cout << f[1][n];
}
