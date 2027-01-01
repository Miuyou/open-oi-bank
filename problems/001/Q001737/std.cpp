#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
int a[N], s[N];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        if (i > 1)
            s[i] = s[i - 1] + (a[i] != a[i - 1]);
    }
    while (q--)
    {
        int l, r, u, v;
        scanf("%d%d%d%d", &l, &r, &u, &v);
        printf("%d\n", 1 + s[r] - s[l] + s[v] - s[u] + (a[r] != a[u]));
    }
}
