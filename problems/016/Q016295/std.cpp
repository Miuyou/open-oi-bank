#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
int root[N], a[N], tot;
vector<int> v;
struct node
{
    int l, r, c;
    long long s;
} t[N * 19];
int add(int p, int l, int r, int i)
{
    int q = ++tot;
    t[q] = t[p];
    ++t[q].c;
    t[q].s += v[i - 1];
    if (l == r)
        return q;
    int m = (l + r) / 2;
    if (i <= m)
        t[q].l = add(t[p].l, l, m, i);
    else
        t[q].r = add(t[p].r, m + 1, r, i);
    return q;
}
long long fee(long long k)
{
    return k * (k - 1) / 2;
}
void query(int x, int y, long long b)
{
    int l = 1, r = v.size();
    long long k = 0, s = 0;
    while (l < r)
    {
        int m = (l + r) / 2, u = t[x].l, w = t[y].l;
        int c = t[w].c - t[u].c;
        long long z = t[w].s - t[u].s;
        if (s + z + fee(k + c) <= b)
        {
            s += z;
            k += c;
            x = t[x].r;
            y = t[y].r;
            l = m + 1;
        }
        else
        {
            x = u;
            y = w;
            r = m;
        }
    }
    long long low = 0, high = t[y].c - t[x].c + 1;
    while (low + 1 < high)
    {
        long long z = (low + high) / 2;
        if (s + v[l - 1] * z + fee(k + z) <= b)
            low = z;
        else
            high = z;
    }
    cout << k + low << " " << s + v[l - 1] * low + fee(k + low) << "\n";
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        v.push_back(a[i]);
    }
    sort(v.begin(), v.end());
    v.erase(unique(v.begin(), v.end()), v.end());
    for (int i = 1; i <= n; ++i)
    {
        int p = lower_bound(v.begin(), v.end(), a[i]) - v.begin() + 1;
        root[i] = add(root[i - 1], 1, v.size(), p);
    }
    while (q--)
    {
        int l, r;
        long long b;
        cin >> l >> r >> b;
        query(root[l - 1], root[r], b);
    }
}
