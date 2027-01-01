#include <bits/stdc++.h>
using namespace std;
const int N = 400000 + 10;
struct edge
{
    int x, l, r;
    bool operator<(const edge &b) const
    {
        return x < b.x;
    }
};
vector<edge> e;
vector<int> y;
int len[N * 4];
bool rev[N * 4];
void change(int p, int l, int r, int a, int b)
{
    if (a <= l && r <= b)
    {
        rev[p] = !rev[p];
        len[p] = y[r + 1] - y[l] - len[p];
        return;
    }
    int mid = (l + r) / 2;
    if (a <= mid)
        change(p * 2, l, mid, a, b);
    if (b > mid)
        change(p * 2 + 1, mid + 1, r, a, b);
    len[p] = len[p * 2] + len[p * 2 + 1];
    if (rev[p])
        len[p] = y[r + 1] - y[l] - len[p];
}
int main()
{
    int n;
    cin >> n;
    while (n--)
    {
        int a, b, c, d;
        scanf("%d%d%d%d", &a, &b, &c, &d);
        e.push_back({a, b, d});
        e.push_back({c, b, d});
        y.push_back(b);
        y.push_back(d);
    }
    sort(e.begin(), e.end());
    sort(y.begin(), y.end());
    y.erase(unique(y.begin(), y.end()), y.end());
    int m = y.size() - 1, last = e[0].x;
    long long ans = 0;
    for (auto [x, l, r] : e)
    {
        ans += 1LL * (x - last) * len[1];
        int a = lower_bound(y.begin(), y.end(), l) - y.begin();
        int b = lower_bound(y.begin(), y.end(), r) - y.begin();
        change(1, 0, m - 1, a, b - 1);
        last = x;
    }
    cout << ans;
}
