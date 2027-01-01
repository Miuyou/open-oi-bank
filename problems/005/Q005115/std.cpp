#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, m, k, a[N];
multiset<int> l, r;
long long sum;
void add(int x)
{
    l.insert(x);
    sum += x;
    if ((int)l.size() > k)
    {
        auto it = prev(l.end());
        r.insert(*it);
        sum -= *it;
        l.erase(it);
    }
}
void del(int x)
{
    auto it = l.find(x);
    if (it == l.end())
        r.erase(r.find(x));
    else
    {
        l.erase(it);
        sum -= x;
        if (!r.empty())
        {
            auto t = r.begin();
            sum += *t;
            l.insert(*t);
            r.erase(t);
        }
    }
}
int main()
{
    cin >> n >> m >> k;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        if (i > m)
            del(a[i - m]);
        add(a[i]);
        if (i >= m)
            printf("%lld %d\n", sum, *l.rbegin());
    }
}
