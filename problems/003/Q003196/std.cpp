#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int n;
ll a[300010], p, q;
void init(ll x, ll y)
{
    p = x ? y : 0;
    q = x ? x : 1;
}
int bad(ll x, ll y)
{
    return x * p != y * q;
}
bool skip(int k)
{
    int i = k == 1 ? 2 : 1;
    init(a[i], a[3]);
    for (int j = 3; j <= n; ++j)
    {
        if (bad(a[i], a[j]))
            return false;
        i = j;
    }
    return true;
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%lld", &a[i]);
    int ans = skip(1) + skip(2);
    init(a[1], a[2]);
    int cnt = 0;
    for (int i = 2; i <= n; ++i)
        cnt += bad(a[i - 1], a[i]);
    for (int i = 3; i <= n; ++i)
    {
        int t = cnt - bad(a[i - 1], a[i]);
        if (i < n)
            t += bad(a[i - 1], a[i + 1]) - bad(a[i], a[i + 1]);
        ans += t == 0;
    }
    cout << ans << "\n";
}
