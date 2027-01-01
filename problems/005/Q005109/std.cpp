#include <bits/stdc++.h>
using namespace std;
int a[200010], c[200010];
set<int> s;
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        if (a[i] <= n + 1)
            ++c[a[i]];
    }
    for (int i = 0; i <= n + 1; ++i)
        if (!c[i])
            s.insert(i);
    while (q--)
    {
        int i, x;
        cin >> i >> x;
        if (a[i] <= n + 1 && !--c[a[i]])
            s.insert(a[i]);
        if (x <= n + 1 && !c[x]++)
            s.erase(x);
        a[i] = x;
        cout << *s.begin() << " " << *next(s.begin()) << "\n";
    }
}
