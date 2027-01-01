#include <bits/stdc++.h>
using namespace std;
int a[200010], f[400010], c[500010];
long long s[500010];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    long long cnt = 0, sum = 0;
    for (int i = 0; i < 2 * n - 1; ++i)
    {
        if (i)
            f[i] = (f[i - 1] + a[(i - 1) % n + 1]) % m;
        if (i >= n)
        {
            int y = f[i - n];
            --c[y];
            s[y] -= i - n;
        }
        int x = f[i];
        cnt += c[x];
        sum += 1LL * c[x] * i - s[x];
        if (i < n)
        {
            ++c[x];
            s[x] += i;
        }
    }
    cout << cnt << ' ' << sum;
}
