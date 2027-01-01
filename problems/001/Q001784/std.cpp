#include <bits/stdc++.h>
using namespace std;
int main()
{
    int q;
    cin >> q;
    map<int, long long> a;
    while (q--)
    {
        char c;
        cin >> c;
        if (c == 'A')
        {
            int x, v;
            cin >> x >> v;
            a[x] += v;
        }
        else
        {
            int l, r, p;
            cin >> l >> r >> p;
            long long sum = 0;
            auto it = a.lower_bound(l);
            while (it != a.end() && it->first <= r)
            {
                sum += it->second;
                it = a.erase(it);
            }
            if (sum)
                a[p] += sum;
            printf("%lld\n", sum);
        }
    }
}
