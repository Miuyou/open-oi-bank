#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int l[N], r[N];
int main()
{
    int q;
    cin >> q;
    map<int, int> a;
    for (int i = 1; i <= q; ++i)
    {
        char c;
        cin >> c;
        if (c == 'A')
        {
            cin >> l[i] >> r[i];
            auto it = a.lower_bound(l[i]);
            int x = 0;
            if (it != a.begin() && r[prev(it)->second] > l[i])
                x = prev(it)->second;
            else if (it != a.end() && it->first < r[i])
                x = it->second;
            if (x)
                r[i] = 0;
            else
                a[l[i]] = i;
            printf("%d\n", x);
        }
        else
        {
            int x;
            cin >> x;
            if (r[x])
            {
                a.erase(l[x]);
                r[x] = 0;
            }
        }
    }
}
