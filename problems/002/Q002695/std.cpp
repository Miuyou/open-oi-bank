#include <bits/stdc++.h>
using namespace std;
const int N = 400000 + 10;
struct event
{
    int x, op, l, r, w;
    bool operator<(const event &a) const
    {
        if (x != a.x)
            return x < a.x;
        return op < a.op;
    }
};
int m;
long long c[2][N];
void add(int k, int x, int w)
{
    for (; x <= m; x += x & -x)
        c[k][x] += w;
}
long long sum(int k, int x)
{
    long long s = 0;
    for (; x; x -= x & -x)
        s += c[k][x];
    return s;
}
int main()
{
    int n;
    cin >> n;
    vector<event> e;
    vector<int> y;
    while (n--)
    {
        int a, b, d, t, w;
        scanf("%d%d%d%d%d", &a, &b, &d, &t, &w);
        e.push_back({a, 1, b, t, w});
        e.push_back({d, -1, b, t, w});
        y.push_back(b);
        y.push_back(t);
    }
    sort(e.begin(), e.end());
    sort(y.begin(), y.end());
    y.erase(unique(y.begin(), y.end()), y.end());
    m = y.size();
    long long ans = 0;
    for (auto [x, op, l, r, w] : e)
    {
        int a = lower_bound(y.begin(), y.end(), l) - y.begin() + 1;
        int b = lower_bound(y.begin(), y.end(), r) - y.begin() + 1;
        if (op == 1)
            ans += w * (sum(0, b - 1) - sum(1, a));
        add(0, a, w * op);
        add(1, b, w * op);
    }
    cout << ans;
}
