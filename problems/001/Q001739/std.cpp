#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
int cnt[N], a[N], b[N];
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        cnt[x]++;
    }
    fill(a, a + n + 1, m + 2);
    int s = 0;
    for (int i = 0; i <= m + 1; ++i)
    {
        a[s] = min(a[s], i);
        b[s] = i;
        s += cnt[i];
    }
    while (q--)
    {
        int l, r, k;
        scanf("%d%d%d", &l, &r, &k);
        printf("%d\n", max(0, min(r, b[k]) - max(l, a[k]) + 1));
    }
}
