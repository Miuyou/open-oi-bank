#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int l[N], r[N];
multiset<int> a, b;
void add(int i, int x, int d)
{
    l[i] = x - d;
    r[i] = x + d;
    a.insert(l[i]);
    b.insert(r[i]);
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        int x, d;
        scanf("%d%d", &x, &d);
        add(i, x, d);
    }
    while (q--)
    {
        int i, x, d;
        scanf("%d%d%d", &i, &x, &d);
        a.erase(a.find(l[i]));
        b.erase(b.find(r[i]));
        add(i, x, d);
        long long u = *a.begin(), v = *b.rbegin();
        long long p = u + (v - u) / 2;
        printf("%lld %lld\n", v - p, p);
    }
}
