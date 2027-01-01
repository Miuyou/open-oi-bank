#include <bits/stdc++.h>
using namespace std;
long long cap;
class Light
{
    long long l, r, d;

public:
    Light(long long x = 0)
    {
        l = clamp(x, 0LL, cap);
        r = clamp(cap + x, 0LL, cap);
        d = l == r ? 0 : x;
    }
    long long get(long long v) const
    {
        return clamp(v + d, l, r);
    }
    Light join(const Light &b) const
    {
        Light t;
        t.l = b.get(l);
        t.r = b.get(r);
        t.d = t.l == t.r ? 0 : d + b.d;
        return t;
    }
};
int main()
{
    int n, m;
    cin >> n >> m >> cap;
    vector<Light> a(n + 1);
    while (m--)
    {
        char op;
        int x, v;
        cin >> op >> x >> v;
        if (op == 'A')
            a[x] = a[x].join(Light(v));
        if (op == 'J')
            a[x] = a[x].join(a[v]);
        if (op == 'Q')
            cout << a[x].get(v) << "\n";
    }
}
