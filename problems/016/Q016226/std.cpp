#include <bits/stdc++.h>
using namespace std;
const int N = 5010;
int a[N], b[N], w[N];
long long f[2][N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
        cin >> b[i];
    for (int i = 1; i <= n; ++i)
        cin >> w[i];
    for (int j = 1; j <= n; ++j)
        f[1][j] = a[j] == b[1] ? w[1] : 0;
    for (int i = 2; i <= n; ++i)
    {
        int p = i & 1;
        long long s = f[p ^ 1][i - 1];
        for (int j = i; j <= n; ++j)
        {
            s = max(s, f[p ^ 1][j]);
            f[p][j] = s + (a[j] == b[i] ? w[i] : 0);
        }
    }
    cout << f[n & 1][n];
}
