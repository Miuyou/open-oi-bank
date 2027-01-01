#include <bits/stdc++.h>
using namespace std;
const int N = 200010, V = 1 << 20;
int n, k, m, a[N], cnt[V];
string s;
void build()
{
    m = n - k + 1;
    int v = 0;
    for (int j = 1; j <= n; ++j)
    {
        v = 2 * v + s[j - 1] - '0';
        if (j > k)
            v -= (s[j - k - 1] - '0') * (1 << k);
        if (j >= k)
            a[j - k + 1] = v;
    }
}
int nearCnt[V];
long long affected(int l, int r)
{
    int x = max(1, l - k + 1), y = min(m, l + k - 1);
    for (int i = x; i <= y; ++i)
        ++nearCnt[a[i]];
    long long sum = 0;
    for (int i = l; i <= r; ++i)
    {
        if (x < i - k + 1)
            --nearCnt[a[x++]];
        if (y < m && y < i + k - 1)
            ++nearCnt[a[++y]];
        sum += cnt[a[i]] - nearCnt[a[i]];
    }
    for (int i = x; i <= y; ++i)
        --nearCnt[a[i]];
    return sum;
}
int main()
{
    int q;
    cin >> n >> k >> q >> s;
    build();
    long long ans = 0;
    for (int j = 1; j <= m; ++j)
    {
        if (j > k)
            ++cnt[a[j - k]];
        ans += cnt[a[j]];
    }
    for (int i = max(1, m - k + 1); i <= m; ++i)
        ++cnt[a[i]];
    while (q--)
    {
        int p;
        cin >> p;
        int l = max(1, p - k + 1), r = min(p, m);
        ans -= affected(l, r);
        for (int i = l; i <= r; ++i)
        {
            --cnt[a[i]];
            a[i] ^= 1 << (i + k - 1 - p);
            ++cnt[a[i]];
        }
        ans += affected(l, r);
        cout << ans << "\n";
    }
}
