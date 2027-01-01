#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int K = 8, M = 128;
int k, n, m, fa[2 * K + 1];

struct Plan
{
    ll w;
    int a[2 * K + 1];
};
vector<Plan> cur, tmp;
bitset<M> basis[M];

int root(int x)
{
    return fa[x] == x ? x : fa[x] = root(fa[x]);
}

void join(int x, int y)
{
    x = root(x);
    y = root(y);
    if (x > y)
        swap(x, y);
    fa[y] = x;
}

void extend(const Plan &a, const Plan &b)
{
    int first[2 * K + 1]{};
    for (int i = 1; i <= 2 * k; ++i)
        fa[i] = i;
    for (int i = 1; i <= k; ++i)
        join(i, a.a[i]);
    for (int i = 1; i <= 2 * k; ++i)
    {
        int x = b.a[i];
        if (!first[x])
            first[x] = i;
        join(first[x], i);
    }
    int id[2 * K + 1]{};
    Plan p{};
    p.w = a.w + b.w;
    for (int i = 1; i <= k; ++i)
    {
        int x = root(i + k);
        if (!id[x])
            id[x] = i;
        p.a[i] = id[x];
    }
    for (int i = 1; i <= k; ++i)
        if (!id[root(i)])
            return;
    tmp.push_back(p);
}

bool insert(const Plan &p)
{
    int mask[K + 1]{};
    for (int j = 2; j <= k; ++j)
        mask[p.a[j]] |= 1 << (j - 2);
    bitset<M> v;
    v[0] = 1;
    for (int j = 2; j <= k; ++j)
        if (mask[j])
            v |= v << mask[j];
    for (int j = m - 1; j >= 0; --j)
        if (v[j])
        {
            if (!basis[j][j])
            {
                basis[j] = v;
                return true;
            }
            v ^= basis[j];
        }
    return false;
}

int main()
{
    cin >> k >> n;
    m = 1 << (k - 1);
    Plan s{};
    for (int i = 1; i <= k; ++i)
        s.a[i] = i;
    cur.push_back(s);
    for (int t = 1; t <= n; ++t)
    {
        tmp.clear();
        for (int j = 1; j <= 3; ++j)
        {
            Plan p{};
            cin >> p.w;
            for (int i = 1; i <= 2 * k; ++i)
                cin >> p.a[i];
            for (auto &a : cur)
                extend(a, p);
        }
        sort(tmp.begin(), tmp.end(), [](const Plan &x, const Plan &y)
             { return x.w < y.w; });
        for (int j = 0; j < m; ++j)
            basis[j].reset();
        cur.clear();
        for (auto &p : tmp)
            if (insert(p))
                cur.push_back(p);
    }
    ll ans = 1LL << 60;
    for (auto &p : cur)
    {
        bool ok = true;
        for (int i = 2; i <= k; ++i)
            if (p.a[i] != 1)
                ok = false;
        if (ok)
            ans = min(ans, p.w);
    }
    cout << (ans == (1LL << 60) ? -1 : ans) << "\n";
    return 0;
}
