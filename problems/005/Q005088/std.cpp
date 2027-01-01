#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
int n, m, s, k, a[N], b[N], c[N];
struct node
{
    int i, j, t;
    long long v;
    bool operator<(const node &x) const
    {
        return v < x.v;
    }
};
priority_queue<node> q;
void put(int i, int j, int t)
{
    if (i < n && j < m && t < s)
        q.push({i, j, t, 1LL * a[i] + b[j] + c[t]});
}
void read(int v[], int len)
{
    for (int i = 0; i < len; ++i)
        cin >> v[i];
    sort(v, v + len, greater<int>());
}
int main()
{
    cin >> n >> m >> s >> k;
    read(a, n);
    read(b, m);
    read(c, s);
    put(0, 0, 0);
    while (k--)
    {
        auto [x, y, z, v] = q.top();
        q.pop();
        printf("%lld%c", v, k ? ' ' : '\n');
        put(x, y, z + 1);
        if (!z)
            put(x, y + 1, 0);
        if (!y && !z)
            put(x + 1, y, 0);
    }
}
