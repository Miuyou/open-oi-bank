#include <bits/stdc++.h>
using namespace std;
const int N = 2010;
long long a[N], b[N], f[N][N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
        cin >> b[i];
    for (int len = 1; len <= n; ++len)
    {
        int d = n - len + 1;
        for (int l = 1; l + len - 1 <= n; ++l)
        {
            int r = l + len - 1;
            f[l][r] = max(a[l] * b[d] + f[l + 1][r], a[r] * b[d] + f[l][r - 1]);
        }
    }
    cout << f[1][n];
}
