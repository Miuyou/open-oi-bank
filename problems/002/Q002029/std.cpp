#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int a[N], b[N];
int main()
{
    int n, m;
    cin >> n >> m;
    long long sum = 0;
    for (int i = 1; i <= n; ++i)
    {
        long long x;
        scanf("%lld", &x);
        a[i] = (x % m + m) % m;
        sum += a[i];
    }
    for (int i = 1; i <= n; ++i)
    {
        long long x;
        scanf("%lld", &x);
        b[i] = (x % m + m) % m;
        sum += b[i];
    }
    sort(a + 1, a + n + 1);
    sort(b + 1, b + n + 1);
    int u = 0, v = 0;
    for (int i = 1, j = n; i <= n && j; ++i)
    {
        if (a[i] + b[j] >= m)
        {
            ++u;
            --j;
        }
    }
    for (int i = 1, j = n; i <= n && j; --j)
    {
        if (a[i] + b[j] < m)
        {
            ++v;
            ++i;
        }
    }
    cout << sum - 1LL * m * u << ' ' << sum - 1LL * m * (n - v);
}
