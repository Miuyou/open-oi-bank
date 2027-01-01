#include <bits/stdc++.h>
using namespace std;
const int N = 2510;
int c[N], w[N], L[N], R[N];
long long f[N][N];
int score(int i, int l, int r)
{
    int x = c[i];
    if (l <= L[x] && R[x] <= r)
        return w[i];
    return 0;
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> c[i] >> w[i];
        if (!L[c[i]])
            L[c[i]] = i;
        R[c[i]] = i;
    }
    for (int len = 1; len <= n; ++len)
        for (int l = 1, r = len; r <= n; ++l, ++r)
            f[l][r] = max(f[l + 1][r] + score(l, l, r), f[l][r - 1] + score(r, l, r));
    cout << f[1][n];
}
