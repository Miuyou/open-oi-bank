#include <bits/stdc++.h>
using namespace std;
map<long long, long long> a;
long long sum;
void add(long long l, long long r)
{
    a[l] = r;
    sum += r - l + 1;
}
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        char c;
        long long l, r;
        cin >> c >> l >> r;
        int d = c == 'A';
        auto it = a.lower_bound(l);
        if (it != a.begin() && prev(it)->second >= l - d)
            --it;
        while (it != a.end() && it->first <= r + d)
        {
            long long x = it->first, y = it->second;
            sum -= y - x + 1;
            it = a.erase(it);
            if (d)
            {
                l = min(l, x);
                r = max(r, y);
            }
            else
            {
                if (x < l)
                    add(x, l - 1);
                if (y > r)
                    add(r + 1, y);
            }
        }
        if (d)
            add(l, r);
        printf("%lld %zu\n", sum, a.size());
    }
}
