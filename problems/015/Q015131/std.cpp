#include <bits/stdc++.h>
using namespace std;
using ll = long long;
struct Event
{
    ll at, after;
};
map<int, Event> a;
ll best = LLONG_MIN;
int len, cnt;
bool last;
void record(ll x, int d)
{
    if (x > best)
    {
        best = x;
        len = d;
        cnt = 1;
    }
    else if (x == best)
    {
        len += d;
        if (!last)
            ++cnt;
    }
    last = (x == best);
}
int main()
{
    int n, T;
    cin >> n >> T;
    a[0] = {0, 0};
    a[T] = {0, 0};
    for (int i = 1; i <= n; ++i)
    {
        int l, r, p, q, w;
        cin >> l >> r >> p >> q >> w;
        if (p)
            a[l].at += w;
        else
            a[l].after += w;
        if (q)
            a[r].after -= w;
        else
            a[r].at -= w;
    }
    int pre = 0;
    ll sum = 0;
    for (auto [x, e] : a)
    {
        if (x > pre)
            record(sum, x - pre);
        sum += e.at;
        record(sum, 0);
        sum += e.after;
        pre = x;
    }
    cout << best << " " << len << " " << cnt;
}
