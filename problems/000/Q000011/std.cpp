#include <bits/stdc++.h>
using namespace std;
const int N = 350 + 10;
const long long INF = 1LL << 60;
int w[N];
long long f[N][N];

int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> w[i];
    for (int len = 2; len <= n + 1; ++len)
    {
        for (int l = 1, r = len; r <= n + 1; ++l, ++r)
        {
            f[l][r] = INF;
            for (int k = l; k < r; ++k)
            {
                f[l][r] = min(f[l][r], w[k] + max(f[l][k], f[k + 1][r]));
            }
        }
    }
    cout << f[1][n + 1] << '\n';
}
