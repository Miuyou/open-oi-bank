#include <bits/stdc++.h>
using namespace std;
const int N = 350 + 10;
int c[N], w[N];
long long f[N][N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> c[i] >> w[i];
    for (int len = 2; len <= n; ++len)
    {
        for (int l = 1; l + len - 1 <= n; ++l)
        {
            int r = l + len - 1;
            f[l][r] = f[l + 1][r];
            for (int j = l + 1; j <= r; ++j)
            {
                if (c[l] + c[j] == 7)
                {
                    long long sum = f[l + 1][j - 1] + min(w[l], w[j]) + f[j + 1][r];
                    f[l][r] = max(f[l][r], sum);
                }
            }
        }
    }
    cout << f[1][n];
}
