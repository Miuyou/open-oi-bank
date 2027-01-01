#include <bits/stdc++.h>
using namespace std;
const int N = 400000 + 10;
struct edge
{
    int x, l, r, w;
    bool operator<(const edge &b) const
    {
        return x < b.x;
    }
};
vector<int> y;
int cnt[N * 4], len[N * 4];
void add(int p, int l, int r, int a, int b, int w)
{
    if (a <= l && r <= b)
        cnt[p] += w;
    else
    {
        int mid = (l + r) / 2;
        if (a <= mid)
            add(p * 2, l, mid, a, b, w);
        if (b > mid)
            add(p * 2 + 1, mid + 1, r, a, b, w);
    }
    if (cnt[p])
        len[p] = y[r + 1] - y[l];
    else if (l == r)
        len[p] = 0;
    else
        len[p] = len[p * 2] + len[p * 2 + 1];
}
long long area(vector<edge> &e)
{
    sort(e.begin(), e.end());
    int m = y.size() - 1, last = e[0].x;
    long long ans = 0;
    for (auto [x, l, r, w] : e)
    {
        ans += 1LL * (x - last) * len[1];
        int a = lower_bound(y.begin(), y.end(), l) - y.begin();
        int b = lower_bound(y.begin(), y.end(), r) - y.begin();
        add(1, 0, m - 1, a, b - 1, w);
        last = x;
    }
    return ans;
}
int main()
{
    int n, m;
    cin >> n >> m;
    vector<edge> e[2];
    for (int i = 0; i < n + m; ++i)
    {
        int a, b, c, d;
        scanf("%d%d%d%d", &a, &b, &c, &d);
        e[i >= n].push_back({a, b, d, 1});
        e[i >= n].push_back({c, b, d, -1});
        y.push_back(b);
        y.push_back(d);
    }
    sort(y.begin(), y.end());
    y.erase(unique(y.begin(), y.end()), y.end());
    long long A = area(e[0]), B = area(e[1]);
    e[0].insert(e[0].end(), e[1].begin(), e[1].end());
    long long C = A + B - area(e[0]);
    cout << C << " " << A - C << " " << B - C;
}
