#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
set<int> a[N];
int main()
{
    int q, mx = 0;
    cin >> q;
    map<int, int> cnt;
    while (q--)
    {
        char c;
        int x;
        cin >> c >> x;
        int &t = cnt[x];
        if (c == 'A' || t)
        {
            if (t)
                a[t].erase(x);
            t += c == 'A' ? 1 : -1;
            if (t)
                a[t].insert(x);
            mx = max(mx, t);
            if (mx && a[mx].empty())
                mx--;
        }
        if (mx)
            printf("%d %zu %d\n", mx, a[mx].size(), *a[mx].begin());
        else
            puts("0 0 0");
    }
}
