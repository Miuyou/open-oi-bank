#include <bits/stdc++.h>
using namespace std;
const int N = 65005;
int f[N][35];
int main()
{
    int n, k, a, b;
    cin >> n >> k >> a >> b;
    if (k == 1)
    {
        cout << (n - 1) * b + max(a, b);
        return 0;
    }
    for (int t = max(a, b);; ++t)
    {
        for (int j = 1; j <= k; ++j)
        {
            f[t][j] = min(n, 1 + f[t - a][j - 1] + f[t - b][j]);
        }
        if (f[t][k] == n)
        {
            cout << t;
            return 0;
        }
    }
}
