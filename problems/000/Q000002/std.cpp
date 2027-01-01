#include <bits/stdc++.h>
using namespace std;
const int N = 600 + 10;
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
        for (int l = 1, r = len; r <= n; ++l, ++r)
        {
            f[l][r] = max(f[l + 1][r], f[l][r - 1]);
            if (c[l] + c[r] == 7)
                f[l][r] = max(f[l][r], f[l + 1][r - 1] + min(w[l], w[r]));
        }
    }
    cout << f[1][n] << '\n';
}
