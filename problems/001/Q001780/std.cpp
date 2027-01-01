#include <bits/stdc++.h>
using namespace std;
int main()
{
    int q;
    cin >> q;
    map<long long, int> a;
    while (q--)
    {
        char c;
        long long t;
        cin >> c >> t;
        if (c == 'S')
        {
            int v;
            cin >> v;
            a[t] = v;
        }
        else if (c == 'D')
            a.erase(t);
        else
        {
            auto it = a.upper_bound(t);
            int x = it == a.begin() ? 0 : prev(it)->second;
            long long y = it == a.end() ? -1 : it->first;
            printf("%d %lld\n", x, y);
        }
    }
}
