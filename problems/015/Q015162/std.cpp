#include <bits/stdc++.h>
using namespace std;
const int N = 60010;
using ll = long long;
ll a[N], tag[N];
int id[N];
vector<int> ord[N];
bool before(int x, int y)
{
    ll u = a[x] + tag[id[x]], v = a[y] + tag[id[y]];
    if (u != v)
        return u > v;
    return x < y;
}
void change(int b, int l, int r, ll x)
{
    vector<int> u, v;
    for (int i : ord[b])
    {
        if (l <= i && i <= r)
        {
            a[i] += x;
            u.push_back(i);
        }
        else
            v.push_back(i);
    }
    merge(u.begin(), u.end(), v.begin(), v.end(), ord[b].begin(), before);
}
int main()
{
    int n, q;
    cin >> n >> q;
    int B = sqrt(n);
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        id[i] = (i - 1) / B;
        ord[id[i]].push_back(i);
    }
    for (int i = 0; i <= id[n]; ++i)
        sort(ord[i].begin(), ord[i].end(), before);
    while (q--)
    {
        int l, r, p;
        ll x;
        cin >> l >> r >> x >> p;
        change(id[l], l, r, x);
        if (id[l] != id[r])
            change(id[r], l, r, x);
        for (int i = id[l] + 1; i < id[r]; ++i)
            tag[i] += x;
        int ans = 1;
        for (int i = 0; i <= id[n]; ++i)
        {
            auto &s = ord[i];
            ans += lower_bound(s.begin(), s.end(), p, before) - s.begin();
        }
        cout << ans << "\n";
    }
}
