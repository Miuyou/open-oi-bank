#include <bits/stdc++.h>
using namespace std;
const int N = 360;
const long long inf = 1LL << 60;
long long x[N][N], X[N][N], y[N][N], Y[N][N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> x[i][i] >> y[i][i];
        X[i][i] = x[i][i];
        Y[i][i] = y[i][i];
    }
    for (int d = 1; d < n; ++d)
        for (int l = 1, r = d + 1; r <= n; ++l, ++r)
        {
            x[l][r] = y[l][r] = inf;
            X[l][r] = Y[l][r] = -inf;
            for (int k = l; k < r; ++k)
            {
                x[l][r] = min(x[l][r], y[l][k] - X[k + 1][r]);
                X[l][r] = max(X[l][r], Y[l][k] - x[k + 1][r]);
                y[l][r] = min(y[l][r], x[l][k] + y[k + 1][r]);
                Y[l][r] = max(Y[l][r], X[l][k] + Y[k + 1][r]);
            }
        }
    cout << max({-x[1][n], X[1][n], -y[1][n], Y[1][n]});
}
