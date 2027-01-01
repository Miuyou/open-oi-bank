#include <bits/stdc++.h>
using namespace std;
const int N = 1000010;
int p[N], mn[N], cnt, a[N];
void init(int n)
{
    for (int i = 2; i <= n; ++i)
    {
        if (!mn[i])
            mn[i] = p[++cnt] = i;
        for (int j = 1; j <= cnt && p[j] <= mn[i] && p[j] <= n / i; ++j)
            mn[i * p[j]] = p[j];
    }
}
int last[N];
int main()
{
    int n, m = 1, l = 1;
    long long ans = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        m = max(m, a[i]);
    }
    init(m);
    for (int i = 1; i <= n; ++i)
    {
        int x = a[i];
        while (x > 1)
        {
            int d = mn[x];
            l = max(l, last[d] + 1);
            last[d] = i;
            while (x % d == 0)
                x /= d;
        }
        ans += i - l + 1;
    }
    cout << ans;
}
