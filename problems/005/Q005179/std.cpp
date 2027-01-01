#include <bits/stdc++.h>
using namespace std;
const int N = 400010;
int fa[N], d[N], cnt;
map<long long, int> id;
int num(long long x)
{
    if (!id.count(x))
    {
        id[x] = ++cnt;
        fa[cnt] = cnt;
    }
    return id[x];
}
int get(int x)
{
    if (fa[x] == x)
        return x;
    int p = fa[x];
    fa[x] = get(p);
    d[x] ^= d[p];
    return fa[x];
}
int main()
{
    long long n;
    int q;
    cin >> n >> q;
    for (int i = 1; i <= q; ++i)
    {
        long long l, r;
        int t;
        cin >> l >> r >> t;
        int x = num(l - 1), y = num(r), a = get(x), b = get(y);
        t ^= d[x] ^ d[y];
        if (a == b && t)
        {
            cout << i - 1;
            return 0;
        }
        fa[a] = b;
        d[a] = t;
    }
    cout << q;
}
