#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], p[N], f[N], cnt;
int main()
{
    int n, m = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        m = max(m, a[i]);
    }
    for (int i = 2; i <= m; ++i)
    {
        if (!f[i])
            p[++cnt] = i, f[i] = 1;
        for (int j = 1; j <= cnt && p[j] <= m / i; ++j)
        {
            f[i * p[j]] = f[i] + 1;
            if (i % p[j] == 0)
                break;
        }
    }
    int ans = 0;
    for (int i = 1; i <= n; ++i)
        ans ^= f[a[i]];
    puts(ans ? "First" : "Second");
}
