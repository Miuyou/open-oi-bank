#include <bits/stdc++.h>
using namespace std;
bitset<2048> f[100010];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int p, q, c;
        cin >> p >> q >> c;
        f[i] = f[p] | f[q];
        f[i].set(c - 1);
        cout << f[i].count() << '\n';
    }
}
