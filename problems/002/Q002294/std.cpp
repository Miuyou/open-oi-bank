#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
long long f[N][3];
int main()
{
    int n;
    cin >> n >> f[1][1];
    f[1][2] = -1e18;
    for (int i = 2; i <= n; ++i)
    {
        int x;
        cin >> x;
        f[i][0] = max(f[i - 1][1], f[i - 1][2]);
        f[i][1] = f[i - 1][0] + x;
        f[i][2] = f[i - 1][1] + x;
    }
    cout << max({f[n][0], f[n][1], f[n][2]});
}
