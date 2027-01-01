#include <bits/stdc++.h>
using namespace std;
int m, tree[1000010];
void add(int x)
{
    for (++x; x <= m; x += x & -x)
        ++tree[x];
}
int query(int x)
{
    int ans = 0;
    for (++x; x; x -= x & -x)
        ans += tree[x];
    return ans;
}
int main()
{
    int n, l, r;
    cin >> n >> m >> l >> r;
    int s = 0;
    long long ans = 0;
    add(0);
    for (int i = 1; i <= n; ++i)
    {
        long long x;
        scanf("%lld", &x);
        s = (s + x % m + m) % m;
        int a = (s - r + m) % m, b = (s - l + m) % m;
        if (a <= b)
            ans += query(b) - query(a - 1);
        else
            ans += i - query(a - 1) + query(b);
        add(s);
    }
    cout << ans;
}
