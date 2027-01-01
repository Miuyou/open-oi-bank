#include <bits/stdc++.h>
using namespace std;
int n;
map<int, int> a;
int calc(int x, int y)
{
    int d = y - x;
    if (d <= 0)
        d += n;
    int k = (d - 1) / 2;
    return a[x] * k + a[y] * (d - k);
}
int main()
{
    int q;
    cin >> n >> q;
    a[0] = 0;
    int ans = 0;
    while (q--)
    {
        int x, c;
        cin >> x >> c;
        auto it = a.lower_bound(x);
        int l = (it == a.begin() ? prev(a.end()) : prev(it))->first;
        if (it == a.end() || it->first != x)
        {
            int r = (it == a.end() ? a.begin() : it)->first;
            ans -= calc(l, r);
            a[x] = c;
            ans += calc(l, x) + calc(x, r);
        }
        else if (a.size() == 1)
        {
            it->second = c;
            ans = n * c;
        }
        else
        {
            int r = (next(it) == a.end() ? a.begin() : next(it))->first;
            ans -= calc(l, x) + calc(x, r);
            it->second = c;
            ans += calc(l, x) + calc(x, r);
        }
        cout << ans << "\n";
    }
}
