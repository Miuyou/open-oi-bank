#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
list<int> a;
list<int>::iterator pos[N];

int cut(int x, int y)
{
    return x && y && abs(x - y) > 1;
}

int main()
{
    int n, q, ans = 0;
    cin >> n >> q;
    auto first = a.insert(a.end(), 0);
    for (int i = 1; i <= n; ++i)
        pos[i] = a.insert(a.end(), i);
    auto mid = a.insert(a.end(), 0);
    auto last = a.insert(a.end(), 0);
    while (q--)
    {
        int x, y;
        cin >> x >> y;
        auto u = next(x ? pos[x] : first), v = next(y ? pos[y] : mid);
        ans -= cut(x, *u) + cut(y, *v);
        ans += cut(x, *v) + cut(y, *u);
        if (u != mid)
            a.splice(last, a, u, mid);
        if (v != last)
            a.splice(mid, a, v, u == mid ? last : u);
        cout << ans << '\n';
    }
}
