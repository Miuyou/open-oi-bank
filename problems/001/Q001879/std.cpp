#include <bits/stdc++.h>
using namespace std;
const int N = 100000 + 10;
vector<int> v[N];
int f[60][N], p[N], que[N], first[N];
char a[N];
int main()
{
    int n, q, l = 0, r = 0;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> p[i];
        v[p[i]].push_back(i);
    }
    cin >> (a + 1);
    for (int i = 1; i <= n; ++i)
    {
        if (a[i] == '0')
            continue;
        first[i] = i;
        que[r++] = i;
    }
    while (l < r)
    {
        int x = que[l++];
        for (auto y : v[x])
        {
            if (first[y])
                continue;
            first[y] = first[x];
            que[r++] = y;
        }
    }
    for (int i = 1; i <= n; ++i)
        f[0][i] = first[p[i]];
    for (int j = 1; j < 60; ++j)
    {
        for (int i = 1; i <= n; ++i)
            f[j][i] = f[j - 1][f[j - 1][i]];
    }
    while (q--)
    {
        int s;
        long long k;
        scanf("%d%lld", &s, &k);
        s = first[s];
        k--;
        for (int i = 0; k && s; ++i, k >>= 1)
            if (k & 1)
                s = f[i][s];
        printf("%d\n", s ? s : -1);
    }
}
