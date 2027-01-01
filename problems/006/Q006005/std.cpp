#include <bits/stdc++.h>
using namespace std;
long long f[200010];
int main()
{
    int q, m;
    cin >> q >> m;
    set<long long> a;
    for (int i = 0; i < m; ++i)
    {
        f[i] = i;
        a.insert(i);
    }
    while (q--)
    {
        int t, x;
        cin >> t >> x;
        x %= m;
        a.erase(f[x]);
        f[x] += t == 1 ? m : -m;
        a.insert(f[x]);
        cout << *a.begin() << '\n';
    }
}
