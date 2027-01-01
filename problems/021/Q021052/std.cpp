#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, m, a[N], c[N], w[N], s[N];
long long b, sum;
multiset<long long> p;
long long cost(int x)
{
    return 1LL * ((s[x] + c[x] - 1) / c[x]) * w[x];
}
void change(int x, int d)
{
    long long v = cost(x);
    p.erase(p.find(v));
    s[x] += d;
    long long u = cost(x);
    sum += u - v;
    p.insert(u);
}
pair<long long, long long> calc(bool ticket)
{
    sum = 0;
    p.clear();
    for (int i = 1; i <= m; ++i)
    {
        p.insert(0);
        s[i] = 0;
    }
    long long cnt = 0, len = 0;
    for (int l = 1, r = 1; r <= n; ++r)
    {
        change(a[r], 1);
        while (sum - (ticket ? *p.rbegin() : 0) > b)
            change(a[l++], -1);
        long long h = r - l + 1;
        cnt += h;
        len += h * (h + 1) / 2;
    }
    return {cnt, len};
}
int main()
{
    cin >> n >> m >> b;
    for (int i = 1; i <= m; ++i)
        cin >> c[i] >> w[i];
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    auto [x, y] = calc(true);
    auto [u, v] = calc(false);
    cout << x - u << " " << y - v;
}
