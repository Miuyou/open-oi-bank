#include <bits/stdc++.h>
using namespace std;
int nxt[1000010];
int main()
{
    int n, q;
    string a, b;
    cin >> n >> q >> a >> b;
    nxt[n + 1] = n + 1;
    for (int i = n; i; --i)
        nxt[i] = a[i - 1] + b[i - 1] - 2 * '0' == 9 ? nxt[i + 1] : i;
    while (q--)
    {
        int l, r;
        scanf("%d%d", &l, &r);
        int p = nxt[l];
        printf("%d\n", p <= r && a[p - 1] + b[p - 1] - 2 * '0' >= 10);
    }
}
