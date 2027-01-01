#include <bits/stdc++.h>
using namespace std;
long long a[200010];
int main()
{
    int n, q;
    cin >> n >> q;
    fill(a + 1, a + n + 1, 1);
    while (q--)
    {
        int op, x, y;
        cin >> op >> x >> y;
        if (op == 1)
        {
            a[x] += a[y];
            a[y] = 0;
        }
        else
            a[x] += y;
        printf("%d %lld\n", __builtin_popcountll(a[x]), a[x] & -a[x]);
    }
}
