#include <bits/stdc++.h>
using namespace std;
int a[500005], nxt[500005];

int main()
{
    int n, d, q;
    cin >> n >> d >> q;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    nxt[n + 1] = n + 1;
    for (int i = n; i > d; --i)
    {
        if (a[i] != a[i - d])
            nxt[i] = i;
        else
            nxt[i] = nxt[i + 1];
    }
    while (q--)
    {
        int l, r;
        cin >> l >> r;
        int j = nxt[l + d];
        cout << (j <= r ? j + d : 0) << '\n';
    }
}
