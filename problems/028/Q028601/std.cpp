#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 100000 + 10;
int n, p[N], s[N], l[N], r[N], a[N], b[N];
ll low[N], x[N];

struct Heap
{
    priority_queue<ll> q;
    ll d = 0;
    void push(ll v)
    {
        q.push(v - d);
    }
    ll top() const
    {
        return q.top() + d;
    }
};

struct Bag
{
    Heap L, R;
    void add(ll u, ll v)
    {
        L.push(u);
        R.push(-v);
        ll h = L.top(), k = -R.top();
        if (h > k)
        {
            L.q.pop();
            R.q.pop();
            L.push(k);
            R.push(-h);
        }
    }
};
Bag f[N];

void join(Bag &u, Bag v)
{
    if (u.L.q.size() < v.L.q.size())
        swap(u, v);
    while (!v.L.q.empty())
    {
        u.add(v.L.top(), -v.R.top());
        v.L.q.pop();
        v.R.q.pop();
    }
}

int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> p[i] >> s[i] >> l[i] >> r[i] >> a[i] >> b[i];
    for (int i = n; i >= 1; --i)
    {
        f[i].add(a[i], b[i]);
        low[i] = f[i].L.top();
        if (i == 1)
            break;
        // 右折点存相反数。反向联动时连同偏移量一起交换。
        f[i].L.d -= r[i];
        f[i].R.d += l[i];
        if (s[i] < 0)
            swap(f[i].L, f[i].R);
        join(f[p[i]], move(f[i]));
    }
    ll ans = 0;
    x[1] = low[1];
    for (int i = 1; i <= n; ++i)
    {
        if (i > 1)
        {
            ll t = s[i] * x[p[i]];
            x[i] = clamp(low[i], t + l[i], t + r[i]);
        }
        ans += max({a[i] - x[i], 0LL, x[i] - b[i]});
    }
    cout << ans << "\n";
    for (int i = 1; i <= n; ++i)
        cout << x[i] << (i == n ? '\n' : ' ');
}
