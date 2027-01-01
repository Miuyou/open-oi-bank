#include <bits/stdc++.h>
using namespace std;
map<int, int> a;
int cnt;
long long sum;
void calc(map<int, int>::iterator i, int d)
{
    if (i == a.begin() || next(i) == a.end())
        return;
    auto [l, u] = *prev(i);
    auto [r, v] = *next(i);
    auto [x, h] = *i;
    long long y = (1LL * (r - x) * u + 1LL * (x - l) * v) / (r - l);
    if (h > y)
    {
        cnt += d;
        sum += d * (h - y);
    }
}
void change(int x, int d)
{
    auto i = a.lower_bound(x);
    if (i != a.begin())
        calc(prev(i), d);
    if (i != a.end() && i->first == x)
    {
        calc(i, d);
        ++i;
    }
    if (i != a.end())
        calc(i, d);
}
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        int x, h;
        cin >> x >> h;
        change(x, -1);
        if (h < 0)
            a.erase(x);
        else
            a[x] = h;
        change(x, 1);
        cout << cnt << " " << sum << "\n";
    }
}
