#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
long long w[N], f[N];
int id1[N], id2[N];
long long solve(long long n, int k)
{
    int t = 0, m = sqrt(n), cnt = 0;
    for (long long l = 1, r; l <= n; l = r + 1)
    {
        long long x = n / l;
        r = n / x;
        w[++t] = x;
        if (x <= m)
            id1[x] = t;
        else
            id2[n / x] = t;
        f[t] = x - 1;
    }
    for (int p = 2; p <= m; ++p)
        if (f[id1[p]] != f[id1[p - 1]])
        {
            for (int j = 1; j <= t && w[j] >= 1LL * p * p; ++j)
            {
                long long x = w[j] / p;
                f[j] -= f[x <= m ? id1[x] : id2[n / x]] - cnt;
            }
            ++cnt;
        }
    long long ans = 0;
    for (int i = 1; i <= k; ++i)
    {
        long long x = n / i;
        ans += f[x <= m ? id1[x] : id2[i]];
    }
    return k ? ans : f[1];
}
int main()
{
    long long n, k;
    cin >> n >> k;
    if (n == k)
    {
        cout << n;
        return 0;
    }
    int m = n / (k + 1);
    cout << n - solve(n, m) + m * solve(k, 0);
}
