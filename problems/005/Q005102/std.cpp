#include <bits/stdc++.h>
using namespace std;
long long a[200010];
map<long long, int> c;
int ans;
void add(long long x, int w)
{
    int &t = c[x];
    ans -= t == 1;
    t += w;
    ans += t == 1;
    if (!t)
        c.erase(x);
}
int main()
{
    int n, q;
    cin >> n >> q;
    add(0, n);
    while (q--)
    {
        int i, x;
        cin >> i >> x;
        add(a[i], -1);
        a[i] += x;
        add(a[i], 1);
        cout << c.size() << " " << ans << "\n";
    }
}
