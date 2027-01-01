#include <bits/stdc++.h>
using namespace std;
int main()
{
    int q, s = 0;
    cin >> q;
    set<int> a;
    while (q--)
    {
        int t, z;
        scanf("%d%d", &t, &z);
        int x = (z + s) % 1000000000 + 1;
        if (t == 1)
        {
            if (a.count(x))
                a.erase(x);
            else
                a.insert(x);
        }
        else
        {
            auto l = a.lower_bound(x), r = a.upper_bound(x);
            if (l == a.begin() || r == a.end())
                s = 0;
            else
            {
                --l;
                s = *r - *l;
            }
            printf("%d\n", s);
        }
    }
}
