#include <bits/stdc++.h>
using namespace std;
const int N = 1500 + 10;
int h[N];
long long f[N][N][2];

int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> h[i];
    for (int len = 1; len <= n; ++len)
    {
        for (int l = 1, r = len; r <= n; ++l, ++r)
        {
            for (int s = 0; s < 2; ++s)
            {
                int x = s == 0 ? h[l - 1] : h[r + 1];
                f[l][r][s] = min(abs(x - h[l]) + f[l + 1][r][0],
                                 abs(x - h[r]) + f[l][r - 1][1]);
            }
        }
    }
    cout << f[1][n][0] << '\n';
}
