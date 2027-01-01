#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int a[N], p[35], need[35], cnt[35], tot, zero;
void add(int x, int v)
{
    if (!x)
    {
        zero += v;
        return;
    }
    for (int i = 1; i <= tot; ++i)
    {
        while (x % p[i] == 0)
        {
            cnt[i] += v;
            x /= p[i];
        }
    }
}
bool check()
{
    if (zero)
        return true;
    for (int i = 1; i <= tot; ++i)
        if (cnt[i] < need[i])
            return false;
    return true;
}
int main()
{
    int n, d;
    cin >> n >> d;
    for (int i = 2; i <= d / i; ++i)
    {
        if (d % i)
            continue;
        p[++tot] = i;
        while (d % i == 0)
        {
            d /= i;
            ++need[tot];
        }
    }
    if (d > 1)
    {
        p[++tot] = d;
        need[tot] = 1;
    }
    long long ans = 0;
    int l = 1;
    for (int r = 1; r <= n; ++r)
    {
        scanf("%d", &a[r]);
        add(a[r], 1);
        while (l <= r && check())
            add(a[l++], -1);
        ans += l - 1;
    }
    cout << ans;
}
