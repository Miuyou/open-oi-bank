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
int main()
{
    cin >> n >> k >> s;
    build();
    long long ans = 0;
    for (int j = 1; j <= m; ++j)
    {
        if (j > k)
            ++cnt[a[j - k]];
        ans += cnt[a[j]];
    }
    cout << ans;
}
