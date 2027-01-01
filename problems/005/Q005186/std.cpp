#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, q, fa[N], sz[N];
int get(int x)
{
    if (fa[x] == x)
        return x;
    return fa[x] = get(fa[x]);
}
bool join(int x, int y)
{
    x = get(x);
    y = get(y);
    if (x == y)
        return false;
    if (sz[x] < sz[y])
        swap(x, y);
    fa[y] = x;
    sz[x] += sz[y];
    return true;
}
void init(int lim)
{
    for (int i = 1; i <= lim; ++i)
        fa[i] = i, sz[i] = 1;
}

multiset<int> a, b;
int sum, k = 1;
void del(int x)
{
    auto it = b.find(x);
    if (it == b.end())
        a.erase(a.find(x));
    else
    {
        b.erase(it);
        sum -= x;
    }
}
void fix()
{
    while (!a.empty() && (int)b.size() < k)
    {
        auto it = prev(a.end());
        b.insert(*it);
        sum += *it;
        a.erase(it);
    }
    while (!a.empty() && !b.empty() && *a.rbegin() > *b.begin())
    {
        int x = *a.rbegin(), y = *b.begin();
        a.erase(prev(a.end()));
        b.erase(b.begin());
        b.insert(x);
        a.insert(y);
        sum += x - y;
    }
}
int main()
{
    cin >> n >> q;
    init(n);
    for (int i = 1; i <= n; ++i)
        a.insert(1);
    while (q--)
    {
        int x, y;
        cin >> x >> y;
        x = get(x);
        y = get(y);
        if (x == y)
            ++k;
        else
        {
            del(sz[x]);
            del(sz[y]);
            join(x, y);
            a.insert(sz[get(x)]);
        }
        fix();
        cout << sum << "\n";
    }
}
